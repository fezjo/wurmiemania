//! Menu / setup screen layout using the original pre-rendered label textures.
//!
//! Coordinates and label sizes come from `analysis/specs/ui_state_machine.md`
//! and `menu_items.dat`. The original does not use a VCL UI: every menu entry
//! is a textured sprite laid out in 640x480 coordinates.

use std::collections::HashMap;

use macroquad::prelude::{
    draw_rectangle, draw_texture_ex, Color, DrawTextureParams, Rect, Vec2, WHITE,
};

use crate::assets::Assets;
use crate::dat::DatBundle;
use crate::font::Font;
use crate::keyboard::{color_for_index, gamepad_control_name, DeviceKind, KeyboardManager};
use crate::marquee::Marquee;
use crate::previews::PreviewAssets;
use crate::sim::settings::{
    CpuStyle, Job, Personality, PlayerKind, PlayerSetup, Settings, GAME_COUNT_OPTIONS, MAX_PLAYERS,
    MAX_TEAMS, SPEED_OPTIONS,
};

pub const MENU_COLOR: Color = Color::new(0.95, 0.95, 0.95, 1.0);
pub const CYAN: Color = Color::new(0.0, 0.95, 1.0, 1.0);
/// Tint that turns the cyan job labels green. The original job popup draws
/// only the `Random` row green (`/tmp/wm/orig_job_modal2.png`).
pub const RANDOM_GREEN: Color = Color::new(1.0, 1.0, 0.0, 1.0);
pub const YELLOW: Color = Color::new(1.0, 0.85, 0.1, 1.0);
pub const RED: Color = Color::new(1.0, 0.2, 0.2, 1.0);

pub const PLAYER_SWATCHES: [&str; MAX_PLAYERS] = [
    "c00ff00", "cff0000", "c0000ff", "c00ffff", "cffff00", "cff00ff", "c00ff80", "c0080ff",
    "c808080", "cff8000", "cff0080", "c8000ff", "cffffff", "cc0c0c0",
];

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum MenuAction {
    Deathmatch,
    TeamDeathmatch,
    Online,
    Setup,
    About,
    Quit,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum SetupHit {
    Back,
    /// Online lobby: Ready / Start match.
    OnlineAction,
    /// Online lobby: host toggles deathmatch / team deathmatch.
    OnlineMode,
    /// Online lobby: host adds a computer opponent in this free colour.
    OnlineAddCpu(usize),
    AllActive,
    AllJobs,
    AllTeams,
    Active(usize),
    Team(usize),
    Job(usize),
    /// The colour square: move this player's controls to another keyboard.
    Color(usize),
    LeftKey(usize),
    RightKey(usize),
    FireKey(usize),
    Bonus,
    SpeedMode,
    StartPosition,
    Games,
    GameNumberFlag,
    GameTimeFlag,
    RealTimeFlag,
    ScoreFlag,
    PositionsFlag,
    Background,
    Sounds,
    Speech,
    Music,
    Volume,
    Stereo,
    PerKeyboard,
    ConstantSpeed,
    FromSpeed,
    ToSpeed,
}

pub struct LabelSizes {
    sizes: HashMap<String, (f32, f32)>,
}

impl LabelSizes {
    pub fn from_dat(data: &DatBundle) -> Self {
        let sizes = data
            .menu_items
            .iter()
            .map(|item| (item.name.clone(), (item.width as f32, item.height as f32)))
            .collect();
        Self { sizes }
    }

    pub fn from_entries<'a>(entries: impl IntoIterator<Item = (&'a str, (f32, f32))>) -> Self {
        Self {
            sizes: entries
                .into_iter()
                .map(|(n, s)| (n.to_string(), s))
                .collect(),
        }
    }

    pub fn get(&self, name: &str) -> Option<(f32, f32)> {
        self.sizes.get(name).copied()
    }
}

/// Single-glyph labels are drawn a little smaller than the pre-rendered text,
/// because their `menu_items.dat` boxes use the tight glyph size while the
/// 32-pixel source canvas includes padding.
const GLYPH_LABEL_SCALE: f32 = 0.85;

/// Horizontal scale for composed fallback labels. The tight, connected look
/// comes from `COMPOSED_TRACKING` in `font.rs`; keep the glyphs at natural
/// width so digits do not become narrower than the pre-rendered labels.
const COMPOSED_X_SCALE: f32 = 1.0;

/// Parse a player-colour texture name (`cRRGGBB`) into a drawable colour.
fn swatch_color(name: &str) -> Option<Color> {
    let hex = name.strip_prefix('c')?;
    if hex.len() != 6 || !hex.bytes().all(|byte| byte.is_ascii_hexdigit()) {
        return None;
    }
    let channel = |range: std::ops::Range<usize>| {
        u8::from_str_radix(&hex[range], 16)
            .ok()
            .map(|v| v as f32 / 255.0)
    };
    Some(Color::new(
        channel(0..2)?,
        channel(2..4)?,
        channel(4..6)?,
        1.0,
    ))
}

/// Draw a label using `menu_items.dat` natural dimensions. Returns false when
/// the texture is missing.
pub fn label(
    font: &Font,
    sizes: &LabelSizes,
    name: &str,
    x: f32,
    y: f32,
    scale: f32,
    color: Color,
) -> bool {
    // Dynamic-font mode: re-render the shipped label from its text.
    // Single-character labels (player numbers, single keys) were drawn from
    // glyph sprites at GLYPH_LABEL_SCALE (0.85). In dynamic mode they keep the
    // full label scale, which reads larger and was preferred on screen.
    if font.draw_named_dynamic(name, x, y, scale, color) {
        return true;
    }
    // Single-character labels are also indexed as glyph textures by `Font`.
    // Drawing the padded 32-pixel glyph canvas at the `menu_items.dat` box
    // would shrink and offset the digit, so compose it through the glyph
    // renderer instead.
    let mut chars = name.chars();
    if let (Some(ch), None) = (chars.next(), chars.next()) {
        if font.has_glyph(ch) {
            font.draw_text(name, x, y, scale * GLYPH_LABEL_SCALE, color);
            return true;
        }
    }

    if let Some(sprite) = font.label_sprite(name) {
        // Draw pre-rendered labels at a **uniform** natural-pixel scale. The
        // `menu_items.dat` box is only a layout/hit box; squashing the 32-px
        // canvas (or the 18-px ink) into its 16-px height thickened horizontal
        // strokes and made long labels such as `Atomic Bomber` look bold.
        // Template matching the original modal against the BMPs puts the ink
        // at `layout + (1,1)` with its natural width/height. Keeping the ink
        // offset also preserves that exact placement.
        let (ink_x, ink_y, ink_w, ink_h) = sprite.ink;
        draw_texture_ex(
            &sprite.texture,
            x + ink_x as f32 * scale,
            y + ink_y as f32 * scale,
            color,
            DrawTextureParams {
                dest_size: Some(Vec2::new(ink_w as f32 * scale, ink_h as f32 * scale)),
                source: Some(Rect::new(
                    ink_x as f32,
                    ink_y as f32,
                    ink_w as f32,
                    ink_h as f32,
                )),
                ..Default::default()
            },
        );
        return true;
    }

    if let Some((w, h)) = sizes.get(name) {
        if let Some(texture) = font.label(name) {
            // Non-text labels that were not loaded into the font: scale the
            // source into the menu box as before.
            draw_texture_ex(
                texture,
                x,
                y,
                color,
                DrawTextureParams {
                    dest_size: Some(Vec2::new(w * scale, h * scale)),
                    ..Default::default()
                },
            );
            return true;
        }
    }

    // Player colour swatches are plain 16x16 images in the manifest but are
    // not loaded into the font. The name itself carries the colour.
    if let Some(color) = swatch_color(name) {
        let (w, h) = sizes.get(name).unwrap_or((16.0, 16.0));
        draw_rectangle(x, y, w * scale, h * scale, color);
        return true;
    }

    if font.label_present(name) {
        return font.draw_label(name, x, y, scale, color);
    }
    // No image for this label: render it from its text with the dynamic
    // font even when the toggle is off.
    if font.draw_named_dynamic_any(name, x, y, scale, color) {
        return true;
    }
    // Key names and a few legacy strings have no _sa texture; compose them
    // from the single-character glyphs as a fallback. Use the same scale as
    // pre-rendered labels, horizontally condensed to the pre-rendered font:
    // the old `scale * 0.7` made numbers without a prepared label (`13`, `14`,
    // volume `20`..`100`) visibly smaller, while raw advances made their gaps
    // wider than `1`..`12` / pre-rendered `50`.
    // The original key-name glyphs are uppercase and cyan; keep both.
    let upper = name.to_uppercase();
    // Digit-only strings (player numbers 13/14, volume values) follow the
    // caller's colour: the pre-rendered `1`..`12` are white, not cyan.
    let tint = if name.chars().all(|c| c.is_ascii_digit()) {
        color
    } else {
        Color::new(
            color.r * CYAN.r,
            color.g * CYAN.g,
            color.b * CYAN.b,
            color.a,
        )
    };
    if font.draw_dynamic(&upper, x, y, scale, tint).is_some() {
        return true;
    }
    font.draw_text_condensed(name, x, y, scale, COMPOSED_X_SCALE, color);
    true
}

/// Draw a label centered inside the supplied rectangle, using its natural size.
pub fn label_centered(
    font: &Font,
    sizes: &LabelSizes,
    name: &str,
    cx: f32,
    cy: f32,
    scale: f32,
    color: Color,
) -> bool {
    if let Some((w, h)) = sizes.get(name) {
        label(
            font,
            sizes,
            name,
            cx - w * scale * 0.5,
            cy - h * scale * 0.5,
            scale,
            color,
        )
    } else {
        label(font, sizes, name, cx, cy, scale, color)
    }
}

/// Colour assigned to a connected input device, or `None` when it is missing.
fn keyboard_color(id: u32, keyboards: &KeyboardManager) -> Option<Color> {
    if id == 0 {
        return None;
    }
    keyboards.index_of(id).map(|index| {
        let [r, g, b] = color_for_index(index);
        Color::new(r as f32 / 255.0, g as f32 / 255.0, b as f32 / 255.0, 1.0)
    })
}

/// Players shown under one physical device. A player is listed there when
/// their binding names this device, or — for keyboards only — when they have
/// no usable binding and therefore fall back to the merged keyboard input.
/// Merged users are returned separately so the caller can mark them with `*`.
fn keyboard_users(
    settings: &Settings,
    device_id: u32,
    available: &[u32],
    gamepad: bool,
) -> (Vec<String>, Vec<String>) {
    let mut assigned = Vec::new();
    let mut merged = Vec::new();
    for (index, player) in settings.players.iter().enumerate() {
        if !player.kind.is_active() {
            continue;
        }
        let id = player.keyboard_id();
        if id == device_id && id != 0 {
            assigned.push(format!("P{}", index + 1));
        } else if !gamepad && (id == 0 || !available.contains(&id)) {
            // No binding, or the bound device is unplugged: `poll` uses the
            // merged snapshot, so this player can use this keyboard too.
            merged.push(format!("P{}*", index + 1));
        }
    }
    (assigned, merged)
}

/// Hover popup for the port-only `Devices:` row: a colour-coded list of the
/// detected keyboards/gamepads and which players are bound to each one.
fn draw_keyboard_list(settings: &Settings, font: &Font, keyboards: &KeyboardManager) {
    let devices = keyboards.devices();
    let rows = devices.len().clamp(1, 8);
    let available: Vec<u32> = devices.iter().map(|device| device.id).collect();
    let any_merged = settings.players.iter().any(|player| {
        if !player.kind.is_active() {
            return false;
        }
        let id = player.keyboard_id();
        id == 0 || !available.contains(&id)
    });
    let mut warnings: Vec<&str> = Vec::new();
    if keyboards.keyd_detected() {
        warnings.push("keyd merges physical keyboards.");
        warnings.push("Exclude a device in /etc/keyd to separate them.");
    }
    if keyboards.xwayland_merged() {
        warnings.push("XWayland merges physical keyboards.");
        warnings.push("Use evdev or a pure X11 session to separate them.");
    }
    let (x, w) = (240.0, 380.0);
    // One-sentence explanation at the top of the panel, wrapped to the width.
    const INTRO: &str =
        "MULTI tells keyboards apart: identical keys on different keyboards belong to different players.";
    const INTRO_LINE_H: f32 = 12.0;
    let mut intro_lines: Vec<String> = Vec::new();
    for word in INTRO.split(' ') {
        match intro_lines.last_mut() {
            Some(line) if font.measure_text_dyn(&format!("{line} {word}"), 0.55) <= w - 12.0 => {
                line.push(' ');
                line.push_str(word);
            }
            _ => intro_lines.push(word.to_string()),
        }
    }
    let intro_h = intro_lines.len() as f32 * INTRO_LINE_H + 6.0;
    let h = 22.0
        + intro_h
        + rows as f32 * 16.0
        + if warnings.is_empty() {
            0.0
        } else {
            warnings.len() as f32 * 12.0 + 2.0
        }
        + if any_merged && !devices.is_empty() {
            12.0
        } else {
            0.0
        };
    // Opens just above the `Devices:` row.
    let y = (DEVICES_Y - 4.0 - h).max(8.0);
    draw_rectangle(x, y, w, h, MODAL_BG);
    let (fx, fy, fw, fh) = modal_frame_rect((x, y, w, h));
    draw_rectangle(fx, fy, fw, 1.0, MODAL_BORDER);
    draw_rectangle(fx, fy + fh - 1.0, fw, 1.0, MODAL_BORDER);
    draw_rectangle(fx, fy, 1.0, fh, MODAL_BORDER);
    draw_rectangle(fx + fw - 1.0, fy, 1.0, fh, MODAL_BORDER);

    for (i, line) in intro_lines.iter().enumerate() {
        font.draw_text_dyn(
            line,
            x + 6.0,
            y + 9.0 + i as f32 * INTRO_LINE_H,
            0.55,
            MENU_COLOR,
        );
    }
    let y = y + intro_h;

    if devices.is_empty() {
        let status: String = keyboards.short_status().chars().take(44).collect();
        font.draw_text_dyn(&status, x + 6.0, y + 4.0, 0.62, MENU_COLOR);
        return;
    }

    for (index, device) in devices.iter().take(8).enumerate() {
        let row_y = y + 5.0 + index as f32 * 16.0;
        let [r, g, b] = color_for_index(index);
        draw_rectangle(
            x + 6.0,
            row_y + 3.0,
            9.0,
            9.0,
            Color::new(r as f32 / 255.0, g as f32 / 255.0, b as f32 / 255.0, 1.0),
        );
        let name: String = device.name.chars().take(30).collect();
        font.draw_text_dyn(&name, x + 21.0, row_y, 0.62, MENU_COLOR);
        let (assigned, merged) =
            keyboard_users(settings, device.id, &available, device.kind.is_gamepad());
        let users: Vec<String> = assigned.into_iter().chain(merged).collect();
        if !users.is_empty() {
            // Right-align the player list and shorten it with "+N" instead of
            // letting a full 14-player match overflow the panel.
            let name_width = font.measure_text_dyn(&name, 0.62);
            let max_width = (w - 14.0 - 21.0 - name_width - 6.0).max(0.0);
            if max_width > 10.0 {
                let mut shown = String::new();
                let mut used = 0usize;
                for user in &users {
                    let candidate = if shown.is_empty() {
                        user.clone()
                    } else {
                        format!("{shown} {user}")
                    };
                    if font.measure_text_dyn(&candidate, 0.62) > max_width {
                        break;
                    }
                    shown = candidate;
                    used += 1;
                }
                if used < users.len() {
                    shown = if shown.is_empty() {
                        format!("+{}", users.len())
                    } else {
                        format!("{shown} +{}", users.len() - used)
                    };
                }
                if font.measure_text_dyn(&shown, 0.62) > max_width {
                    shown = format!("+{}", users.len());
                }
                let width = font.measure_text_dyn(&shown, 0.62);
                font.draw_text_dyn(&shown, x + w - 8.0 - width, row_y, 0.62, CYAN);
            }
        }
    }
    let warning_y = y + 5.0 + rows as f32 * 16.0;
    for (index, line) in warnings.iter().enumerate() {
        font.draw_text_dyn(line, x + 6.0, warning_y + index as f32 * 12.0, 0.55, YELLOW);
    }
    if any_merged && !devices.is_empty() {
        font.draw_text_dyn(
            "* = merged keyboard input",
            x + 6.0,
            warning_y + warnings.len() as f32 * 12.0,
            0.55,
            YELLOW,
        );
    }
}

/// Greedy word-wrap using the same measurement as the dynamic text draw.
fn wrap_text(font: &Font, text: &str, max_width: f32, scale: f32) -> Vec<String> {
    let mut lines = Vec::new();
    let mut line = String::new();
    for word in text.split_whitespace() {
        if line.is_empty() {
            line.push_str(word);
            continue;
        }
        let candidate = format!("{line} {word}");
        if font.measure_text_dyn(&candidate, scale) <= max_width {
            line = candidate;
        } else {
            lines.push(std::mem::take(&mut line));
            line.push_str(word);
        }
    }
    if !line.is_empty() {
        lines.push(line);
    }
    lines
}

/// Port-only ability preview pane. The image is letterboxed in the top part,
/// with the job name and the marquee's description of the job beneath it.
/// Jobs without a mirrored web-site screenshot use a neutral "NO PREVIEW"
/// panel.
fn draw_job_preview(font: &Font, sizes: &LabelSizes, previews: &PreviewAssets, job: Job) {
    let (x, y, w, h) = (JOB_PREVIEW_X, JOB_PREVIEW_Y, JOB_PREVIEW_W, JOB_PREVIEW_H);
    draw_rectangle(x, y, w, h, MODAL_BG);
    let (fx, fy, fw, fh) = modal_frame_rect((x, y, w, h));
    draw_rectangle(fx, fy, fw, 1.0, MODAL_BORDER);
    draw_rectangle(fx, fy + fh - 1.0, fw, 1.0, MODAL_BORDER);
    draw_rectangle(fx, fy, 1.0, fh, MODAL_BORDER);
    draw_rectangle(fx + fw - 1.0, fy, 1.0, fh, MODAL_BORDER);

    // Leave room below the image for the caption and the wrapped description.
    let area = (x + 5.0, y + 5.0, w - 10.0, 130.0);
    match previews.get(job) {
        Some(texture) => {
            let (iw, ih) = (texture.width(), texture.height());
            let scale = (area.2 / iw).min(area.3 / ih);
            let (dw, dh) = (iw * scale, ih * scale);
            draw_texture_ex(
                texture,
                area.0 + (area.2 - dw) * 0.5,
                area.1 + (area.3 - dh) * 0.5,
                WHITE,
                DrawTextureParams {
                    dest_size: Some(Vec2::new(dw, dh)),
                    ..Default::default()
                },
            );
        }
        None => {
            let text = "NO PREVIEW";
            let tw = font.measure_text(text, 0.5);
            font.draw_text(
                text,
                area.0 + (area.2 - tw) * 0.5,
                area.1 + area.3 * 0.5 - 8.0,
                0.5,
                CYAN,
            );
        }
    }
    label_centered(
        font,
        sizes,
        job.label(),
        x + w * 0.5,
        y + 145.0,
        0.9,
        MENU_COLOR,
    );
    if let Some(description) = job.description() {
        const DESCRIPTION_SCALE: f32 = 0.55;
        const DESCRIPTION_LINE_H: f32 = 12.0;
        const MAX_DESCRIPTION_LINES: usize = 3;
        let upper = description.to_uppercase();
        let lines = wrap_text(font, &upper, w - 14.0, DESCRIPTION_SCALE);
        for (index, line) in lines.iter().take(MAX_DESCRIPTION_LINES).enumerate() {
            let line_width = font.measure_text_dyn(line, DESCRIPTION_SCALE);
            font.draw_text_dyn(
                line,
                x + (w - line_width) * 0.5,
                y + 157.0 + index as f32 * DESCRIPTION_LINE_H,
                DESCRIPTION_SCALE,
                CYAN,
            );
        }
    }
}

pub fn item_rect(
    sizes: &LabelSizes,
    name: &str,
    x: f32,
    y: f32,
    scale: f32,
) -> (f32, f32, f32, f32) {
    let (w, h) = sizes.get(name).unwrap_or((80.0, 16.0));
    (x, y, w * scale, h * scale)
}

/// Hover growth rate per second, read from `0x89f3cc` (x87 extended `0.3`).
///
/// Original (`ProcessMenuItemSize`): every frame multiplies the sprite's **current**
/// width/height by `1 + 0.3*dt` while hovered and by `1 - 0.3*dt` otherwise,
/// then clamps a hovered sprite to `1.05` (`0x89f3dc`) times its natural size.
/// There is no sine wave.
pub const HOVER_RATE: f32 = 0.3;
/// Hover scale cap, read from `0x89f3dc` (x87 extended `1.05`).
pub const HOVER_MAX: f32 = 1.05;

/// Per-item hover scale state, reproducing the original's per-frame
/// multiplicative grow/shrink. Items keep their own scale across frames; a
/// sprite does not jump back to 1.0 when the mouse leaves.
pub struct HoverState<K: Eq + std::hash::Hash + Copy> {
    scales: HashMap<K, f32>,
}

impl<K: Eq + std::hash::Hash + Copy> Default for HoverState<K> {
    fn default() -> Self {
        Self {
            scales: HashMap::new(),
        }
    }
}

impl<K: Eq + std::hash::Hash + Copy> HoverState<K> {
    pub fn new() -> Self {
        Self::default()
    }

    /// Advance every tracked item by one frame. Call once per frame, even when
    /// nothing is hovered, so items shrink smoothly after the mouse leaves.
    pub fn update(&mut self, hovered: Option<K>, dt: f32) {
        let dt = dt.clamp(0.0, 0.1);
        for (key, scale) in self.scales.iter_mut() {
            if Some(*key) == hovered {
                *scale = (*scale * (1.0 + HOVER_RATE * dt)).min(HOVER_MAX);
            } else {
                *scale = (*scale * (1.0 - HOVER_RATE * dt)).max(1.0);
            }
        }
        if let Some(key) = hovered {
            self.scales
                .entry(key)
                .or_insert_with(|| (1.0 * (1.0 + HOVER_RATE * dt)).min(HOVER_MAX));
        }
        // Drop fully shrunk non-hovered entries; keep the current one.
        self.scales
            .retain(|key, scale| Some(*key) == hovered || *scale > 1.000_1);
    }

    pub fn get(&self, key: K) -> f32 {
        self.scales.get(&key).copied().unwrap_or(1.0)
    }
}

/// Natural size of a label: its `menu_items.dat` box, else measured from the font.
pub fn label_size(font: &Font, sizes: &LabelSizes, name: &str) -> (f32, f32) {
    sizes.get(name).unwrap_or_else(|| {
        // Key names and a few composed strings have no `menu_items.dat`
        // entry; measure the condensed bitmap font so the centre is correct.
        (
            font.measure_dynamic(&name.to_uppercase(), 1.0)
                .unwrap_or_else(|| font.measure_text_condensed(name, 1.0, COMPOSED_X_SCALE))
                .max(8.0),
            16.0,
        )
    })
}

/// Size of free text drawn with the dynamic label font (no shipped label).
pub fn dynamic_text_size(font: &Font, text: &str) -> (f32, f32) {
    (
        font.measure_dynamic(text, 1.0).unwrap_or(8.0).max(8.0),
        16.0,
    )
}

/// [`label_scaled_from_centre`] for text that has no shipped label: the same
/// dynamic font, plain `color` (no cyan key-name tint), scaled about its centre.
pub fn text_scaled_from_centre(
    font: &Font,
    text: &str,
    x: f32,
    y: f32,
    base_scale: f32,
    scale: f32,
    color: Color,
) {
    let (w, h) = dynamic_text_size(font, text);
    let cx = x + w * base_scale * 0.5;
    let cy = y + h * base_scale * 0.5;
    font.draw_dynamic(
        text,
        cx - w * scale * 0.5,
        cy - h * scale * 0.5,
        scale,
        color,
    );
}

/// Draw a label that is scaled around its **centre**, not its top-left corner.
///
/// `x`/`y` are the unscaled layout position and `base_scale` is the scale the
/// layout was authored for. When `scale` differs (hover pulse), the visible
/// rectangle stays centred on the same point instead of growing right/down.
#[allow(clippy::too_many_arguments)]
pub fn label_scaled_from_centre(
    font: &Font,
    sizes: &LabelSizes,
    name: &str,
    x: f32,
    y: f32,
    base_scale: f32,
    scale: f32,
    color: Color,
) -> bool {
    let (w, h) = label_size(font, sizes, name);
    let cx = x + w * base_scale * 0.5;
    let cy = y + h * base_scale * 0.5;
    label(
        font,
        sizes,
        name,
        cx - w * scale * 0.5,
        cy - h * scale * 0.5,
        scale,
        color,
    )
}

fn hit(rect: (f32, f32, f32, f32), mx: f32, my: f32) -> bool {
    let (x, y, w, h) = rect;
    mx > x && mx < x + w && my > y && my < y + h
}

/// `mania` sprite: 256x256 centred at (320, 144) in the menu (`ProcessGamestate, Unit1.pas 4640-4711`)
/// and moved to y = 106 by the setup renderer (`prepare_deathmatchsetup`).
const LOGO_SIZE: f32 = 256.0;
const LOGO_X: f32 = 320.0 - LOGO_SIZE / 2.0;
const LOGO_MENU_Y: f32 = 144.0 - LOGO_SIZE / 2.0;
const LOGO_SETUP_Y: f32 = 106.0 - LOGO_SIZE / 2.0;

pub struct MainMenu {
    pub hovered: Option<MenuAction>,
    anim: HoverState<MenuAction>,
}

impl Default for MainMenu {
    fn default() -> Self {
        Self::new()
    }
}

impl MainMenu {
    pub fn new() -> Self {
        Self {
            hovered: None,
            anim: HoverState::new(),
        }
    }

    pub fn hover(&mut self, mx: f32, my: f32) {
        let checks = [
            (
                MenuAction::Deathmatch,
                "deathmatch",
                270.0,
                160.0,
                115.0,
                16.0,
                1.2,
            ),
            (
                MenuAction::TeamDeathmatch,
                "team_deathmatch",
                270.0,
                190.0,
                168.0,
                16.0,
                1.2,
            ),
            (MenuAction::Online, "online", 270.0, 215.0, 56.0, 16.0, 1.2),
            (MenuAction::Setup, "set_up", 270.0, 240.0, 56.0, 19.0, 1.2),
            (MenuAction::About, "about", 270.0, 290.0, 60.0, 16.0, 1.2),
            (MenuAction::Quit, "quit", 270.0, 340.0, 45.0, 18.0, 1.2),
        ];
        self.hovered = checks
            .iter()
            .find(|(_, _, x, y, w, h, s)| hit((*x, *y, *w * *s, *h * *s), mx, my))
            .map(|(action, ..)| *action);
        self.anim
            .update(self.hovered, macroquad::prelude::get_frame_time());
    }

    pub fn click(&self) -> Option<MenuAction> {
        self.hovered
    }

    #[allow(clippy::too_many_arguments)]
    pub fn draw(
        &self,
        font: &Font,
        sizes: &LabelSizes,
        assets: &Assets,
        marquee: &Marquee,
        warning: Option<&str>,
    ) {
        // Logo is a gfx texture, not a menu label.
        if let Some(entry) = assets.find("gfx", "wurmiemania") {
            if let Some(sprite) = assets.get(entry) {
                macroquad::prelude::draw_texture_ex(
                    &sprite.texture,
                    LOGO_X,
                    LOGO_MENU_Y,
                    WHITE,
                    macroquad::prelude::DrawTextureParams {
                        dest_size: Some(macroquad::prelude::Vec2::new(LOGO_SIZE, LOGO_SIZE)),
                        ..Default::default()
                    },
                );
            }
        }

        let items = [
            (MenuAction::Deathmatch, "deathmatch", 270.0, 160.0, 1.2),
            (
                MenuAction::TeamDeathmatch,
                "team_deathmatch",
                270.0,
                190.0,
                1.2,
            ),
            (MenuAction::Online, "online", 270.0, 215.0, 1.2),
            (MenuAction::Setup, "set_up", 270.0, 240.0, 1.2),
            (MenuAction::About, "about", 270.0, 290.0, 1.2),
            (MenuAction::Quit, "quit", 270.0, 340.0, 1.2),
        ];
        for (action, name, x, y, base) in items {
            let scale = base * self.anim.get(action);
            label_scaled_from_centre(font, sizes, name, x, y, base, scale, MENU_COLOR);
        }
        // Credit labels.
        label(font, sizes, "ultimately", 10.0, 420.0, 1.0, WHITE);
        label(font, sizes, "glscene", 480.0, 420.0, 1.0, WHITE);
        label(font, sizes, "copyright", 210.0, 460.0, 1.0, WHITE);

        if let Some(w) = warning {
            let x = if w == "select_more_teams" {
                262.0
            } else {
                250.0
            };
            label(font, sizes, w, x, 110.0, 1.2, RED);
        }
        marquee.draw(font);
    }
}

/// Clickable value items of the setup's bottom section: id, material,
/// top-left and base scale (`prepare_deathmatchsetup`; values are scale 1.0, the
/// stereo glyphs 1.1). Shared by drawing and hit testing.
fn bottom_values(settings: &Settings) -> Vec<(SetupHit, String, f32, f32, f32)> {
    let on_off = |on: bool| if on { "on" } else { "off" }.to_string();
    let show_hide = |show: bool, off: &str| if show { "show" } else { off }.to_string();
    let mut v = vec![
        (SetupHit::Bonus, on_off(settings.bonuses), 100.0, 302.0, 1.0),
        (
            SetupHit::SpeedMode,
            if settings.constant_speed {
                "constant"
            } else {
                "accelerating"
            }
            .to_string(),
            100.0,
            327.0,
            1.0,
        ),
    ];
    if settings.constant_speed {
        let name = format!("{}b", settings.constant_speed());
        v.push((SetupHit::ConstantSpeed, name, 222.0, 329.0, 1.0));
    } else {
        let from = format!("{}b", settings.from_speed());
        let to = format!("{}b", settings.to_speed());
        v.push((SetupHit::FromSpeed, from, 320.0, 329.0, 1.0));
        v.push((SetupHit::ToSpeed, to, 448.0, 329.0, 1.0));
    }
    let start = START_POSITION_NAMES[settings.start_position.min(5) as usize];
    v.extend([
        (
            SetupHit::StartPosition,
            start.to_string(),
            222.0,
            351.0,
            1.0,
        ),
        (
            SetupHit::Games,
            format!("{}b", settings.game_count()),
            200.0,
            377.0,
            1.0,
        ),
        (
            SetupHit::GameNumberFlag,
            show_hide(settings.show_game_number, "hide"),
            520.0,
            375.0,
            1.0,
        ),
        (
            SetupHit::GameTimeFlag,
            show_hide(settings.show_game_time, "hide"),
            200.0,
            391.0,
            1.0,
        ),
        (
            SetupHit::RealTimeFlag,
            show_hide(settings.show_real_time, "hide"),
            520.0,
            391.0,
            1.0,
        ),
        (
            SetupHit::ScoreFlag,
            show_hide(settings.show_score, "hide"),
            200.0,
            407.0,
            1.0,
        ),
        (
            SetupHit::PositionsFlag,
            show_hide(settings.show_positions, "surprise"),
            520.0,
            407.0,
            1.0,
        ),
        (
            SetupHit::Background,
            on_off(settings.background_effect),
            230.0,
            431.0,
            1.0,
        ),
        (SetupHit::Sounds, on_off(settings.sounds), 114.0, 455.0, 1.0),
        (SetupHit::Speech, on_off(settings.speech), 256.0, 455.0, 1.0),
        (SetupHit::Music, on_off(settings.music), 387.0, 455.0, 1.0),
        (
            SetupHit::Stereo,
            if settings.stereo_swap {
                "rightleft"
            } else {
                "leftright"
            }
            .to_string(),
            450.0,
            439.0,
            1.1,
        ),
    ]);
    v
}

// ---------------------------------------------------------------------------
// Online menu (before the lobby): host, join by code, open rooms
// ---------------------------------------------------------------------------

/// What the pointer can act on in the online menu.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum OnlineMenuHit {
    Back,
    Server,
    Host,
    Code,
    Join,
    Room(usize),
}

/// Everything the online menu shows; the app owns the state.
pub struct OnlineMenuView<'a> {
    pub server: &'a str,
    pub editing_server: bool,
    pub code: &'a str,
    pub editing_code: bool,
    /// Host and Join are unavailable while connecting.
    pub busy: bool,
    /// One line under the actions: progress, or an error (`true`).
    pub message: Option<(&'a str, bool)>,
    pub rooms: &'a [(String, u32)],
    /// Shown instead of the room list when it is empty.
    pub empty_note: &'a str,
}

const OM_X: f32 = 26.0;
const OM_SERVER: (f32, f32, f32, f32) = (OM_X, 84.0, 590.0, 20.0);
const OM_HOST: (f32, f32, f32, f32) = (OM_X, 122.0, 130.0, 20.0);
const OM_CODE: (f32, f32, f32, f32) = (170.0, 154.0, 110.0, 20.0);
const OM_JOIN: (f32, f32, f32, f32) = (310.0, 154.0, 52.0, 20.0);
const OM_ROOMS_Y: f32 = 224.0;
const OM_ROOM_H: f32 = 20.0;
pub const OM_MAX_ROOMS: usize = 9;
const OM_MESSAGE_Y: f32 = 198.0;

pub struct OnlineMenu {
    pub hovered: Option<OnlineMenuHit>,
    anim: HoverState<OnlineMenuHit>,
}

impl Default for OnlineMenu {
    fn default() -> Self {
        Self::new()
    }
}

impl OnlineMenu {
    pub fn new() -> Self {
        Self {
            hovered: None,
            anim: HoverState::new(),
        }
    }

    pub fn hit_test(rooms: usize, busy: bool, mx: f32, my: f32) -> Option<OnlineMenuHit> {
        if hit((574.0, 454.0, 48.0 * 1.1, 15.0 * 1.1), mx, my) {
            return Some(OnlineMenuHit::Back);
        }
        if hit(OM_SERVER, mx, my) {
            return Some(OnlineMenuHit::Server);
        }
        if busy {
            return None;
        }
        if hit(OM_HOST, mx, my) {
            return Some(OnlineMenuHit::Host);
        }
        if hit(OM_CODE, mx, my) {
            return Some(OnlineMenuHit::Code);
        }
        if hit(OM_JOIN, mx, my) {
            return Some(OnlineMenuHit::Join);
        }
        (0..rooms.min(OM_MAX_ROOMS))
            .find(|&row| {
                hit(
                    (
                        OM_X + 14.0,
                        OM_ROOMS_Y + 22.0 + row as f32 * OM_ROOM_H,
                        360.0,
                        OM_ROOM_H - 2.0,
                    ),
                    mx,
                    my,
                )
            })
            .map(OnlineMenuHit::Room)
    }

    pub fn hover(&mut self, rooms: usize, busy: bool, mx: f32, my: f32) {
        self.hovered = Self::hit_test(rooms, busy, mx, my);
        self.anim
            .update(self.hovered, macroquad::prelude::get_frame_time());
    }

    pub fn click(&self) -> Option<OnlineMenuHit> {
        self.hovered
    }

    pub fn draw(&self, view: &OnlineMenuView, font: &Font, sizes: &LabelSizes, assets: &Assets) {
        if let Some(entry) = assets.find("gfx", "wurmiemania") {
            if let Some(sprite) = assets.get(entry) {
                draw_texture_ex(
                    &sprite.texture,
                    LOGO_X,
                    LOGO_SETUP_Y,
                    WHITE,
                    DrawTextureParams {
                        dest_size: Some(Vec2::new(LOGO_SIZE, LOGO_SIZE)),
                        ..Default::default()
                    },
                );
            }
        }
        let anim = &self.anim;
        let grey = Color::new(0.55, 0.55, 0.6, 1.0);
        let action = |text: &str, rect: (f32, f32, f32, f32), id: OnlineMenuHit, enabled: bool| {
            let color = if enabled { MENU_COLOR } else { grey };
            let scale = if enabled { anim.get(id) } else { 1.0 };
            text_scaled_from_centre(font, text, rect.0, rect.1, 1.2, 1.2 * scale, color);
        };
        let blink = (macroquad::prelude::get_time() * 2.0) as i64 % 2 == 0;
        let caret = |editing: bool| if editing && blink { "_" } else { "" };

        // Server: label, then the address in the value colour.
        text_scaled_from_centre(font, "Server:", OM_X, OM_SERVER.1, 1.1, 1.1, MENU_COLOR);
        let server = format!("{}{}", view.server, caret(view.editing_server));
        let hovered = anim.get(OnlineMenuHit::Server);
        text_scaled_from_centre(font, &server, 120.0, OM_SERVER.1, 1.0, hovered, CYAN);

        action("Host game", OM_HOST, OnlineMenuHit::Host, !view.busy);

        text_scaled_from_centre(font, "Join room:", OM_X, OM_CODE.1, 1.2, 1.2, MENU_COLOR);
        let code = if view.code.is_empty() && !view.editing_code {
            ("4 letters".to_string(), grey)
        } else {
            (format!("{}{}", view.code, caret(view.editing_code)), CYAN)
        };
        let code_scale = if view.busy {
            1.0
        } else {
            anim.get(OnlineMenuHit::Code)
        };
        text_scaled_from_centre(font, &code.0, OM_CODE.0, OM_CODE.1, 1.0, code_scale, code.1);
        action("Join", OM_JOIN, OnlineMenuHit::Join, !view.busy);

        if let Some((message, is_error)) = view.message {
            let color = if is_error { RED } else { MENU_COLOR };
            text_scaled_from_centre(font, message, OM_X, OM_MESSAGE_Y, 0.9, 0.9, color);
        }

        text_scaled_from_centre(
            font,
            "Open rooms:",
            OM_X,
            OM_ROOMS_Y - 4.0 - 2.0,
            1.1,
            1.1,
            MENU_COLOR,
        );
        if view.rooms.is_empty() {
            text_scaled_from_centre(
                font,
                view.empty_note,
                OM_X + 14.0,
                OM_ROOMS_Y + 22.0,
                0.9,
                0.9,
                grey,
            );
        }
        for (row, (code, players)) in view.rooms.iter().take(OM_MAX_ROOMS).enumerate() {
            let line = format!(
                "{code}   {players} {}",
                if *players == 1 {
                    "computer"
                } else {
                    "computers"
                }
            );
            let y = OM_ROOMS_Y + 22.0 + row as f32 * OM_ROOM_H;
            let scale = anim.get(OnlineMenuHit::Room(row));
            text_scaled_from_centre(font, &line, OM_X + 14.0, y, 1.0, scale, CYAN);
        }

        label_scaled_from_centre(
            font,
            sizes,
            "back",
            574.0,
            454.0,
            1.1,
            1.1 * anim.get(OnlineMenuHit::Back),
            MENU_COLOR,
        );
    }
}

/// Online lobby Ready / Start button: x, y, width, height.
const ONLINE_ACTION: (f32, f32, f32, f32) = (340.0, 346.0, 200.0, 22.0);

/// Online lobby mode row (right column, beside the bonus row).
const ONLINE_MODE: (f32, f32, f32, f32) = (340.0, 300.0, 230.0, 20.0);

const START_POSITION_NAMES: [&str; 6] = [
    "into_the_middle",
    "away_from_the_middle",
    "circle",
    "proportional_random",
    "random",
    "race",
];

pub struct SetupScreen {
    pub hovered: Option<SetupHit>,
    anim: HoverState<SetupHit>,
}

impl Default for SetupScreen {
    fn default() -> Self {
        Self::new()
    }
}

impl SetupScreen {
    pub fn new() -> Self {
        Self {
            hovered: None,
            anim: HoverState::new(),
        }
    }

    pub fn hover(&mut self, settings: &Settings, sizes: &LabelSizes, mx: f32, my: f32) {
        self.hovered = self.hit_test(settings, sizes, mx, my);
        self.anim
            .update(self.hovered, macroquad::prelude::get_frame_time());
    }

    pub fn click(&self) -> Option<SetupHit> {
        self.hovered
    }

    pub fn hit_test(
        &self,
        settings: &Settings,
        sizes: &LabelSizes,
        mx: f32,
        my: f32,
    ) -> Option<SetupHit> {
        let header = [
            (SetupHit::AllTeams, "team", 84.0, 78.0, 52.0, 16.0),
            (SetupHit::AllActive, "active", 158.0, 78.0, 61.0, 16.0),
            (SetupHit::AllJobs, "job", 476.0, 78.0, 35.0, 16.0),
        ];
        for (id, _, x, y, w, h) in header {
            if hit((x, y, w * 1.1, h * 1.1), mx, my) {
                return Some(id);
            }
        }
        if hit((574.0, 454.0, 48.0 * 1.1, 15.0 * 1.1), mx, my) {
            return Some(SetupHit::Back);
        }
        for i in 0..MAX_PLAYERS {
            // 14 rows must end above the bottom section at y=302.
            let y = 98.0 + 14.0 * i as f32;
            if settings.players[i].kind.is_active() && hit((4.0, y, 20.0, 14.0), mx, my) {
                return Some(SetupHit::Color(i));
            }
            if hit((84.0, y, 52.0 * 1.1, 14.0 * 1.1), mx, my) {
                return Some(SetupHit::Team(i));
            }
            if hit((158.0, y, 61.0 * 1.1, 14.0 * 1.1), mx, my) {
                return Some(SetupHit::Active(i));
            }
            if hit((256.0, y, 40.0 * 1.1, 14.0 * 1.1), mx, my) {
                return Some(SetupHit::LeftKey(i));
            }
            if hit((329.0, y, 54.0 * 1.1, 14.0 * 1.1), mx, my) {
                return Some(SetupHit::RightKey(i));
            }
            if hit((402.0, y, 40.0 * 1.1, 14.0 * 1.1), mx, my) {
                return Some(SetupHit::FireKey(i));
            }
            if hit((476.0, y, 120.0 * 1.1, 14.0 * 1.1), mx, my) {
                return Some(SetupHit::Job(i));
            }
        }
        for (id, name, x, y, scale) in bottom_values(settings) {
            let (rx, ry, rw, rh) = item_rect(sizes, &name, x, y, scale);
            if hit((rx, ry, rw, rh), mx, my) {
                return Some(id);
            }
        }
        // Port extension: the word of the sound rows toggles it too, and the
        // volume and device rows exist only in the port.
        let bottom = [
            (SetupHit::Sounds, 26.0, 455.0, 130.0, 16.0),
            (SetupHit::Speech, 170.0, 455.0, 130.0, 16.0),
            (SetupHit::Music, 314.0, 455.0, 140.0, 16.0),
            // Right of `Background Effect`, above `Music`, left of the stereo
            // glyphs; 18 px covers the 17-px rendered label ink.
            (
                SetupHit::Volume,
                VOLUME_LABEL_X,
                VOLUME_Y,
                VOLUME_ROW_W,
                18.0,
            ),
            (SetupHit::PerKeyboard, DEVICES_X, DEVICES_Y, 128.0, 18.0),
        ];
        for (id, x, y, w, h) in bottom {
            if id == SetupHit::PerKeyboard && !KeyboardManager::per_device_supported() {
                continue;
            }
            if hit((x, y, w * 1.1, h * 1.1), mx, my) {
                return Some(id);
            }
        }
        None
    }

    pub fn draw(
        &self,
        settings: &Settings,
        font: &Font,
        sizes: &LabelSizes,
        assets: &Assets,
        key_name: impl Fn(u8) -> String,
        keyboards: &KeyboardManager,
    ) {
        // Logo.
        if let Some(entry) = assets.find("gfx", "wurmiemania") {
            if let Some(sprite) = assets.get(entry) {
                macroquad::prelude::draw_texture_ex(
                    &sprite.texture,
                    LOGO_X,
                    LOGO_SETUP_Y,
                    WHITE,
                    macroquad::prelude::DrawTextureParams {
                        dest_size: Some(macroquad::prelude::Vec2::new(LOGO_SIZE, LOGO_SIZE)),
                        ..Default::default()
                    },
                );
            }
        }

        let anim = &self.anim;
        let item_scale = |id: Option<SetupHit>| match id {
            Some(id) => 1.1 * anim.get(id),
            _ => 1.1,
        };
        let s = |name: &str, x: f32, y: f32, id: Option<SetupHit>| {
            label_scaled_from_centre(font, sizes, name, x, y, 1.1, item_scale(id), MENU_COLOR);
        };
        // Fourteen player rows must fit above the bottom section at y=302.
        // Use a slightly smaller base scale than the headers.
        let row_item_scale = |id: Option<SetupHit>| match id {
            Some(id) => 0.9 * anim.get(id),
            _ => 0.9,
        };
        let row_c = |name: &str, x: f32, y: f32, id: Option<SetupHit>, color: Color| {
            label_scaled_from_centre(font, sizes, name, x, y, 0.9, row_item_scale(id), color);
        };

        // Port-only device-routing toggle. The value row sits above the player
        // table; hovering it opens the colour-coded keyboard/gamepad list.
        // Hidden where the platform cannot separate keyboards.
        if KeyboardManager::per_device_supported() {
            // Port-only label: same 1.1x scale and font as the neighbouring labels.
            label(
                font, sizes, "devices", DEVICES_X, DEVICES_Y, 1.1, MENU_COLOR,
            );
            row_c(
                if settings.per_keyboard {
                    "multi"
                } else {
                    "single"
                },
                DEVICES_X + 93.0,
                DEVICES_Y,
                Some(SetupHit::PerKeyboard),
                CYAN,
            );
        }
        self.draw_player_rows(settings, font, sizes, &key_name, keyboards, None, false);

        s("back", 574.0, 454.0, Some(SetupHit::Back));
        self.draw_rules(settings, font, sizes);
        self.draw_local_options(settings, font, sizes);
        // Draw the port-only keyboard list last so it sits above the player
        // rows and header instead of being painted over.
        if self.hovered == Some(SetupHit::PerKeyboard) {
            draw_keyboard_list(settings, font, keyboards);
        }
    }

    /// Background effect, sounds, speech, music and volume: this computer's own
    /// options, shown on the setup screen and in the online lobby.
    pub fn draw_local_options(&self, settings: &Settings, font: &Font, sizes: &LabelSizes) {
        let anim = &self.anim;
        for (name, x, y) in [
            ("background_effect", 26.0, 430.0),
            ("sounds", 26.0, 454.0),
            ("speech", 170.0, 454.0),
            ("music", 314.0, 454.0),
        ] {
            label_scaled_from_centre(font, sizes, name, x, y, 1.1, 1.1, MENU_COLOR);
        }
        for (id, name, x, y, base) in bottom_values(settings) {
            if id.is_match_rule() {
                continue;
            }
            label_scaled_from_centre(
                font,
                sizes,
                &name,
                x,
                y,
                base,
                base * anim.get(id),
                MENU_COLOR,
            );
        }
        // Port-only title-case label (`Volume:`) with a rendered serif style,
        // then the value in the same cyan used by the other setting rows.
        label(
            font,
            sizes,
            "volume",
            VOLUME_LABEL_X,
            VOLUME_Y,
            1.1,
            MENU_COLOR,
        );
        let volume_text = if settings.volume == 0 {
            "off".to_string()
        } else {
            settings.volume.to_string()
        };
        label_scaled_from_centre(
            font,
            sizes,
            &volume_text,
            VOLUME_VALUE_X,
            VOLUME_Y,
            1.0,
            1.1 * anim.get(SetupHit::Volume),
            CYAN,
        );
    }

    /// Header and the fourteen player rows. With `roster` set (online lobby)
    /// the Active column shows who owns each colour instead of the local
    /// player kind; other computers' rows are dimmed and read-only.
    #[allow(clippy::too_many_arguments)]
    pub fn draw_player_rows(
        &self,
        settings: &Settings,
        font: &Font,
        sizes: &LabelSizes,
        key_name: &dyn Fn(u8) -> String,
        keyboards: &KeyboardManager,
        roster: Option<&[RowOwner; MAX_PLAYERS]>,
        add_cpu: bool,
    ) {
        let anim = &self.anim;
        let s = |name: &str, x: f32, y: f32, id: Option<SetupHit>| {
            let scale = match id {
                Some(id) => 1.1 * anim.get(id),
                _ => 1.1,
            };
            label_scaled_from_centre(font, sizes, name, x, y, 1.1, scale, MENU_COLOR);
        };
        let row_item_scale = |id: Option<SetupHit>| match id {
            Some(id) => 0.9 * anim.get(id),
            _ => 0.9,
        };
        let row_c = |name: &str, x: f32, y: f32, id: Option<SetupHit>, color: Color| {
            label_scaled_from_centre(font, sizes, name, x, y, 0.9, row_item_scale(id), color);
        };
        let row_s = |name: &str, x: f32, y: f32, id: Option<SetupHit>| {
            row_c(name, x, y, id, MENU_COLOR);
        };
        let grey = Color::new(0.55, 0.55, 0.6, 1.0);
        for (name, x, id) in [
            ("player", 7.0, None),
            (
                "team",
                84.0,
                if roster.is_none() {
                    Some(SetupHit::AllTeams)
                } else {
                    None
                },
            ),
            (
                "active",
                158.0,
                if roster.is_none() {
                    Some(SetupHit::AllActive)
                } else {
                    None
                },
            ),
            ("left", 256.0, None),
            ("right", 329.0, None),
            ("fire", 402.0, None),
            (
                "job",
                476.0,
                if roster.is_none() {
                    Some(SetupHit::AllJobs)
                } else {
                    None
                },
            ),
        ] {
            s(name, x, 78.0, id);
        }
        for (i, swatch) in PLAYER_SWATCHES.iter().enumerate().take(MAX_PLAYERS) {
            let y = 98.0 + 14.0 * i as f32;
            let p = settings.players[i];
            let owner = roster.map(|r| &r[i]);
            // Player number. 1..12 have pre-rendered labels. 13/14 are
            // composed; normalize their tallest digit to the 15-px height of
            // the pre-rendered two-digit labels so they do not look larger.
            let number = (i + 1).to_string();
            if font.label_sprite(&number).is_some() {
                row_s(&number, 26.0, y + 2.0, None);
            } else {
                let max_h = number
                    .chars()
                    .filter_map(|ch| font.glyph_ink_height(ch))
                    .max()
                    .unwrap_or(15);
                let v_scale = 15.0 / max_h as f32;
                label_scaled_from_centre(
                    font,
                    sizes,
                    &number,
                    26.0,
                    y + 2.0,
                    0.9,
                    v_scale,
                    MENU_COLOR,
                );
            }
            // Colour swatch; clicking it moves the player to another keyboard.
            label(font, sizes, swatch, 7.0, y + 2.0, 0.75, WHITE);
            match owner {
                Some(RowOwner::Free) => {
                    row_c(
                        "free",
                        158.0,
                        y,
                        Some(SetupHit::Active(i)),
                        Color::new(0.7, 0.7, 0.75, 1.0),
                    );
                    if add_cpu {
                        row_c(
                            "add_cpu",
                            256.0,
                            y,
                            Some(SetupHit::OnlineAddCpu(i)),
                            MENU_COLOR,
                        );
                    }
                    continue;
                }
                Some(RowOwner::Other {
                    name,
                    team,
                    job,
                    cpu,
                }) => {
                    row_c(
                        &team.clamp(&1, &(MAX_TEAMS as u8)).to_string(),
                        84.0,
                        y,
                        None,
                        grey,
                    );
                    row_c(name, 158.0, y, None, grey);
                    if let Some((personality, difficulty)) = cpu {
                        row_c(personality, 256.0, y, None, grey);
                        row_c(difficulty, 329.0, y, None, grey);
                    }
                    row_c(job, 476.0, y, None, grey);
                    continue;
                }
                _ => {}
            }
            // Team digit + c.
            label_scaled_from_centre(
                font,
                sizes,
                &p.team.clamp(1, MAX_TEAMS as u8).to_string(),
                84.0,
                y,
                0.9,
                row_item_scale(Some(SetupHit::Team(i))),
                CYAN,
            );
            // Active type.
            let active = match owner {
                Some(_) if p.kind != PlayerKind::Cpu => "you",
                _ => p.kind.label(),
            };
            row_s(active, 158.0, y, Some(SetupHit::Active(i)));
            // The stored device kind is authoritative even while unplugged.
            let is_gamepad = keyboards
                .device(p.keyboard_id())
                .map(|device| device.kind == DeviceKind::Gamepad)
                .unwrap_or_else(|| p.input_is_gamepad());
            let control_name = |code: u8| {
                if is_gamepad {
                    gamepad_control_name(code)
                } else {
                    key_name(code)
                }
            };
            // Colour-coded input assignment (port-only).
            if settings.per_keyboard || is_gamepad {
                if let Some(color) = keyboard_color(p.keyboard_id(), keyboards) {
                    draw_rectangle(247.0, y + 3.0, 6.0, 6.0, color);
                }
            }
            // Controls. A computer opponent has no keys: the cells show its
            // personality and difficulty and clicking one cycles it.
            if p.kind == PlayerKind::Cpu {
                let style = p.cpu_style();
                row_s(
                    style.personality.short_label(),
                    256.0,
                    y,
                    Some(SetupHit::LeftKey(i)),
                );
                row_s(
                    style.difficulty_label(),
                    329.0,
                    y,
                    Some(SetupHit::RightKey(i)),
                );
            } else {
                row_s(
                    &control_name(p.key_left),
                    256.0,
                    y,
                    Some(SetupHit::LeftKey(i)),
                );
                row_s(
                    &control_name(p.key_right),
                    329.0,
                    y,
                    Some(SetupHit::RightKey(i)),
                );
                row_s(
                    &control_name(p.key_fire),
                    402.0,
                    y,
                    Some(SetupHit::FireKey(i)),
                );
            }
            // Job.
            row_s(p.job().label(), 476.0, y, Some(SetupHit::Job(i)));
        }
    }

    /// The match-rule rows of the setup screen (bonus .. positions). Only the
    /// rule values are hoverable; the online lobby shows them to everyone and
    /// lets the host edit them.
    pub fn draw_rules(&self, settings: &Settings, font: &Font, sizes: &LabelSizes) {
        let anim = &self.anim;
        let label_at = |name: &str, x: f32, y: f32| {
            label_scaled_from_centre(font, sizes, name, x, y, 1.1, 1.1, MENU_COLOR);
        };
        for (name, x, y) in [
            ("bonus", 26.0, 302.0),
            ("speed", 26.0, 326.0),
            ("starting_position", 26.0, 350.0),
            ("score_limit", 26.0, 374.0),
            ("game_number", 340.0, 374.0),
            ("game_time", 26.0, 390.0),
            ("real_time", 340.0, 390.0),
            ("score", 26.0, 406.0),
            ("positions", 340.0, 406.0),
        ] {
            label_at(name, x, y);
        }
        if !settings.constant_speed {
            label_at("from", 240.0, 327.0);
            label_at("to", 400.0, 327.0);
        }
        for (id, name, x, y, base) in bottom_values(settings) {
            if !id.is_match_rule() {
                continue;
            }
            label_scaled_from_centre(
                font,
                sizes,
                &name,
                x,
                y,
                base,
                base * anim.get(id),
                MENU_COLOR,
            );
        }
    }

    /// Online lobby: the setup screen's player table and rule rows with
    /// ownership in the Active column. Only the host can edit the rules, so
    /// for everyone else the rule values do not react to the mouse.
    #[allow(clippy::too_many_arguments)]
    pub fn draw_online(
        &self,
        players: &Settings,
        rules: &Settings,
        local: &Settings,
        roster: &[RowOwner; MAX_PLAYERS],
        font: &Font,
        sizes: &LabelSizes,
        assets: &Assets,
        key_name: &dyn Fn(u8) -> String,
        keyboards: &KeyboardManager,
        action: (&str, bool),
        mode: (&str, bool),
        add_cpu: bool,
    ) {
        if let Some(entry) = assets.find("gfx", "wurmiemania") {
            if let Some(sprite) = assets.get(entry) {
                draw_texture_ex(
                    &sprite.texture,
                    LOGO_X,
                    LOGO_SETUP_Y,
                    WHITE,
                    DrawTextureParams {
                        dest_size: Some(Vec2::new(LOGO_SIZE, LOGO_SIZE)),
                        ..Default::default()
                    },
                );
            }
        }
        self.draw_player_rows(
            players,
            font,
            sizes,
            key_name,
            keyboards,
            Some(roster),
            add_cpu,
        );
        self.draw_rules(rules, font, sizes);
        self.draw_local_options(local, font, sizes);
        let anim = &self.anim;
        label_scaled_from_centre(
            font,
            sizes,
            "mode",
            ONLINE_MODE.0,
            ONLINE_MODE.1 + 2.0,
            1.1,
            1.1,
            MENU_COLOR,
        );
        let (mode_text, mode_editable) = mode;
        let mode_scale = if mode_editable {
            anim.get(SetupHit::OnlineMode)
        } else {
            1.0
        };
        label_scaled_from_centre(
            font,
            sizes,
            mode_text,
            ONLINE_MODE.0 + 80.0,
            ONLINE_MODE.1 + 3.0,
            1.0,
            mode_scale,
            MENU_COLOR,
        );
        label_scaled_from_centre(
            font,
            sizes,
            "back",
            574.0,
            454.0,
            1.1,
            1.1 * anim.get(SetupHit::Back),
            MENU_COLOR,
        );
        let (text, enabled) = action;
        let color = if enabled {
            YELLOW
        } else {
            Color::new(0.5, 0.5, 0.55, 1.0)
        };
        let scale = if enabled {
            anim.get(SetupHit::OnlineAction)
        } else {
            1.0
        };
        label_scaled_from_centre(
            font,
            sizes,
            text,
            ONLINE_ACTION.0,
            ONLINE_ACTION.1,
            1.2,
            1.2 * scale,
            color,
        );
    }

    /// Hover test for the online lobby: only what the local computer may
    /// change reacts. `host` unlocks the rule rows.
    pub fn hover_online(
        &mut self,
        rules: &Settings,
        local: &Settings,
        sizes: &LabelSizes,
        roster: &[RowOwner; MAX_PLAYERS],
        host: bool,
        can_add_cpu: bool,
        mx: f32,
        my: f32,
    ) {
        let action = hit(
            (
                ONLINE_ACTION.0,
                ONLINE_ACTION.1,
                ONLINE_ACTION.2,
                ONLINE_ACTION.3,
            ),
            mx,
            my,
        );
        // Every free colour has an "Add CPU" cell where a player's left key is.
        let add_cpu_row = (0..MAX_PLAYERS).find(|&i| {
            roster[i] == RowOwner::Free && hit((256.0, 98.0 + 14.0 * i as f32, 72.0, 15.0), mx, my)
        });
        self.hovered = if action {
            Some(SetupHit::OnlineAction)
        } else if host && hit(ONLINE_MODE, mx, my) {
            Some(SetupHit::OnlineMode)
        } else if let Some(slot) = add_cpu_row.filter(|_| can_add_cpu) {
            Some(SetupHit::OnlineAddCpu(slot))
        } else {
            // This computer's own options are laid out from its own settings.
            let own = self
                .hit_test(local, sizes, mx, my)
                .filter(|hit| !hit.is_match_rule() && hit_is_local_option(*hit));
            own.or_else(|| self.hit_test(rules, sizes, mx, my))
                .filter(|hit| online_hit_allowed(*hit, roster, host))
        };
        self.anim
            .update(self.hovered, macroquad::prelude::get_frame_time());
    }
}

/// Who holds a colour in the online lobby, as seen by the local computer.
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum RowOwner {
    Free,
    Mine,
    Other {
        name: String,
        team: u8,
        job: String,
        /// Personality and difficulty labels of a computer opponent.
        cpu: Option<(String, String)>,
    },
}

impl SetupHit {
    /// The match rules (everything the host edits in the online lobby).
    pub fn is_match_rule(self) -> bool {
        matches!(
            self,
            SetupHit::Bonus
                | SetupHit::SpeedMode
                | SetupHit::StartPosition
                | SetupHit::Games
                | SetupHit::GameNumberFlag
                | SetupHit::GameTimeFlag
                | SetupHit::RealTimeFlag
                | SetupHit::ScoreFlag
                | SetupHit::PositionsFlag
                | SetupHit::ConstantSpeed
                | SetupHit::FromSpeed
                | SetupHit::ToSpeed
        )
    }
}

pub fn online_hit_allowed(hit: SetupHit, roster: &[RowOwner; MAX_PLAYERS], host: bool) -> bool {
    match hit {
        SetupHit::Active(i) => !matches!(roster[i], RowOwner::Other { .. }),
        SetupHit::Team(i)
        | SetupHit::Job(i)
        | SetupHit::LeftKey(i)
        | SetupHit::RightKey(i)
        | SetupHit::FireKey(i) => roster[i] == RowOwner::Mine,
        SetupHit::Background
        | SetupHit::Sounds
        | SetupHit::Speech
        | SetupHit::Music
        | SetupHit::Volume
        | SetupHit::Stereo => true,
        SetupHit::Back
        | SetupHit::OnlineAction
        | SetupHit::OnlineMode
        | SetupHit::OnlineAddCpu(_) => true,
        other => host && other.is_match_rule(),
    }
}

// ---------------------------------------------------------------------------
// Modal dialogs (spec §3.3)
// ---------------------------------------------------------------------------

/// Which player record a modal writes to. The original uses id 99/199 to apply
/// a choice to all twelve rows.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum ModalTarget {
    Player(usize),
    All,
}

impl ModalTarget {
    /// Player row used to anchor the popup. `All` uses the same position as a
    /// click on the header row (`-1` in the original arithmetic).
    pub fn anchor_row(self) -> f32 {
        match self {
            Self::Player(index) => index.min(MAX_PLAYERS - 1) as f32,
            Self::All => -1.0,
        }
    }

    pub fn index(self) -> Option<usize> {
        match self {
            Self::Player(index) => Some(index.min(MAX_PLAYERS - 1)),
            Self::All => None,
        }
    }
}

/// Which speed value a speed picker edits.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum SpeedTarget {
    Constant,
    From,
    To,
}

impl SpeedTarget {
    pub fn label(self) -> &'static str {
        match self {
            Self::Constant => "constant",
            Self::From => "from",
            Self::To => "to",
        }
    }

    /// Current speed index (0…9) for the selected target.
    pub fn index(self, settings: &Settings) -> u8 {
        match self {
            Self::Constant => settings.constant_speed_index,
            Self::From => settings.from_speed_index,
            Self::To => settings.to_speed_index,
        }
    }
}

/// Rebinding slot. Kept separate from `app::KeySlot` so the UI module has no
/// dependency on the application shell.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum KeySlot {
    Left,
    Right,
    Fire,
}

impl KeySlot {
    pub fn label(self) -> &'static str {
        match self {
            Self::Left => "left",
            Self::Right => "right",
            Self::Fire => "fire",
        }
    }
}

/// Active modal dialog on the setup screen.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Modal {
    PlayerType {
        target: ModalTarget,
    },
    Job {
        target: ModalTarget,
        /// Panel top-left, already clamped to the 640x480 frame.
        anchor: (f32, f32),
    },
    Rebind {
        player: usize,
        slot: KeySlot,
        /// Panel top-left, already clamped to the 640x480 frame.
        anchor: (f32, f32),
    },
    StartPosition,
    Games {
        anchor: (f32, f32),
    },
    Speed {
        target: SpeedTarget,
        anchor: (f32, f32),
    },
    Team {
        player: usize,
        anchor: (f32, f32),
    },
    /// Port extension: the `Team` column header opens the same picker, but the
    /// chosen value is written to every active player.
    TeamAll {
        anchor: (f32, f32),
    },
    /// Port extension: the difficulty cell of a `cpu` row opens this list;
    /// the digits `1`..`5` pick a level while it is open.
    Difficulty {
        player: usize,
        anchor: (f32, f32),
    },
    /// Port extension: a plain list of numbers for a setting (volume, the bot
    /// speed-up).
    Values {
        list: ValueList,
        anchor: (f32, f32),
    },
}

/// The settings that are picked from a [`Modal::Values`] list.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum ValueList {
    Volume,
    BotSpeedup,
}

impl ValueList {
    pub fn values(self) -> &'static [u8] {
        match self {
            Self::Volume => &[0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100],
            Self::BotSpeedup => &[1, 2, 3, 4, 6, 8, 12, 16],
        }
    }

    pub fn label(self, value: u8) -> String {
        match self {
            Self::Volume => format!("{value}%"),
            Self::BotSpeedup if value <= 1 => "off".to_string(),
            Self::BotSpeedup => format!("{value}x"),
        }
    }

    pub fn current(self, settings: &Settings) -> u8 {
        match self {
            Self::Volume => settings.volume,
            Self::BotSpeedup => settings.bot_speedup,
        }
    }
}

const VALUES_PANEL_W: f32 = 96.0;
fn values_panel_h(list: ValueList) -> f32 {
    16.0 + list.values().len() as f32 * PICKER_ROW
}

/// Result of clicking inside an active modal. `Cancel` is returned for clicks
/// that miss every choice, matching the original “id 0 = back” behaviour.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum ModalChoice {
    PlayerKind(ModalTarget, PlayerKind),
    Job(ModalTarget, Job),
    StartPosition(u8),
    Games(u8),
    Speed(SpeedTarget, u8),
    Team(usize, u8),
    TeamAll(u8),
    /// A `cpu` player's difficulty (1..=5).
    Difficulty(usize, u8),
    /// A value picked from a [`Modal::Values`] list.
    Value(ValueList, u8),
    Cancel,
}

/// Change a slot's type. The key cells of a computer opponent hold its
/// personality and difficulty: entering that type restores the style the slot
/// last had (balanced, normal at first) and leaving it brings the slot's
/// default keys back.
fn set_kind(player: &mut PlayerSetup, slot: usize, kind: PlayerKind) {
    if player.kind == kind {
        return;
    }
    if kind == PlayerKind::Cpu {
        player.set_cpu_style(player.cpu_memory);
    } else if player.kind == PlayerKind::Cpu {
        let keys = Settings::default().players[slot];
        player.key_left = keys.key_left;
        player.key_right = keys.key_right;
    }
    player.kind = kind;
}

impl ModalChoice {
    pub fn is_cancel(self) -> bool {
        matches!(self, Self::Cancel)
    }

    /// Apply a selected value to the settings image. Returns false for
    /// [`ModalChoice::Cancel`] (and for any out-of-range value).
    ///
    /// `ModalTarget::All` writes the player-type/job choice to all twelve
    /// records, matching the original header-row modals.
    pub fn apply(self, settings: &mut Settings) -> bool {
        match self {
            Self::PlayerKind(target, kind) => {
                match target {
                    ModalTarget::All => {
                        for (index, player) in settings.players.iter_mut().enumerate() {
                            set_kind(player, index, kind);
                        }
                    }
                    ModalTarget::Player(index) => {
                        let index = index.min(MAX_PLAYERS - 1);
                        set_kind(&mut settings.players[index], index, kind);
                    }
                }
                true
            }
            Self::Job(target, job) => {
                let code = job.code();
                match target {
                    ModalTarget::All => {
                        for player in &mut settings.players {
                            player.job = code;
                        }
                    }
                    ModalTarget::Player(index) => {
                        settings.players[index.min(MAX_PLAYERS - 1)].job = code;
                    }
                }
                true
            }
            Self::StartPosition(value) if value <= 5 => {
                settings.start_position = value;
                true
            }
            Self::Games(value) if (value as usize) < GAME_COUNT_OPTIONS.len() => {
                settings.game_count_index = value;
                true
            }
            Self::Speed(target, value) if (value as usize) < SPEED_OPTIONS.len() => {
                match target {
                    SpeedTarget::Constant => settings.constant_speed_index = value,
                    SpeedTarget::From => settings.from_speed_index = value,
                    SpeedTarget::To => settings.to_speed_index = value,
                }
                true
            }
            Self::Team(player, team) if (1..=MAX_TEAMS as u8).contains(&team) => {
                settings.players[player.min(MAX_PLAYERS - 1)].team = team;
                true
            }
            Self::Value(list, value) if list.values().contains(&value) => {
                match list {
                    ValueList::Volume => settings.volume = value,
                    ValueList::BotSpeedup => settings.bot_speedup = value,
                }
                true
            }
            Self::Difficulty(player, level)
                if (CpuStyle::MIN_DIFFICULTY..=CpuStyle::MAX_DIFFICULTY).contains(&level) =>
            {
                let p = &mut settings.players[player.min(MAX_PLAYERS - 1)];
                if p.kind != PlayerKind::Cpu {
                    return false;
                }
                let style = p.cpu_style();
                p.set_cpu_style(CpuStyle::new(style.personality, level));
                true
            }
            Self::TeamAll(team) if (1..=MAX_TEAMS as u8).contains(&team) => {
                for player in &mut settings.players {
                    if player.kind.is_active() {
                        player.team = team;
                    }
                }
                true
            }
            _ => false,
        }
    }
}

// Panel/choice geometry. All coordinates are 640x480, Y down.
const PLAYER_TYPE_PANEL_X: f32 = 132.0;
// `ProcessGamestate, Unit1.pas 4868-5109`: height 0x5e = 94, width 0x7a = 122. The port adds one
// row (the computer opponent with its personality and difficulty), so the height is 94 + 16. The
// panel is wide enough for the 90-px `cpuiq10` label at x=148 plus the original margin.
const PLAYER_TYPE_PANEL_W: f32 = 122.0;
const PLAYER_TYPE_PANEL_H: f32 = 110.0;
/// Rows of the player-type popup, top to bottom (not the value order). The old test kinds
/// (`cpu_easy` .. `cpu_master`) load as a `cpu` of the closest level.
const PLAYER_TYPE_ROWS: [PlayerKind; 5] = [
    PlayerKind::Human,
    PlayerKind::Off,
    PlayerKind::CpuIq0,
    PlayerKind::CpuIq10,
    PlayerKind::Cpu,
];

/// Top of the popup for a row. The taller port popup would run off the
/// bottom of the screen for the last rows, so it slides up to fit.
fn player_type_panel_y(target: ModalTarget) -> f32 {
    (58.0 + PLAYER_TYPE_ROW * target.anchor_row()).min(480.0 - PLAYER_TYPE_PANEL_H - 4.0)
}
const PLAYER_TYPE_CHOICE_X: f32 = 148.0;
/// First row is 16 px below the panel top (`ProcessGamestate, Unit1.pas 4868-5109`).
const PLAYER_TYPE_CHOICE_Y: f32 = 16.0;
const PLAYER_TYPE_ROW: f32 = 16.0;
const PLAYER_TYPE_ROW_W: f32 = 90.0;

const JOB_PANEL_X: f32 = 440.0;
const JOB_PANEL_W: f32 = 188.0;
const JOB_PANEL_H: f32 = 368.0;
/// Port-only ability preview pane, immediately left of the job popup.
const JOB_PREVIEW_X: f32 = 246.0;
const JOB_PREVIEW_Y: f32 = 8.0;
const JOB_PREVIEW_W: f32 = 182.0;
const JOB_PREVIEW_H: f32 = 208.0;
const JOB_CHOICE_X: f32 = 456.0;
/// First row is 16 px below the panel top (`prepare_deathmatchsetup_nested_6, Unit1.pas 3829-3859`).
const JOB_CHOICE_TOP: f32 = 16.0;
const JOB_ROW: f32 = 16.0;
const JOB_ROW_W: f32 = 172.0;

const REBIND_PANEL_W: f32 = 138.0;
const REBIND_PANEL_H: f32 = 66.0;
const REBIND_MOUSE_DX: f32 = -69.0;
const REBIND_MOUSE_DY: f32 = 18.0;

const START_PANEL: (f32, f32, f32, f32) = (206.0, 341.0, 260.0, 128.0);
const START_PREVIEW_X: f32 = 464.0;
const START_PREVIEW_SIZE: f32 = 64.0;
/// Port correction: the original capture places the diagram at y=298, but
/// the user wants it level with the 341..469 selection panel. Center it
/// vertically beside the panel.
const START_PREVIEW_Y: f32 = START_PANEL.1 + (START_PANEL.3 - START_PREVIEW_SIZE) * 0.5;
const START_CHOICE_X: f32 = 222.0;
const START_CHOICE_Y: [f32; 6] = [357.0, 373.0, 389.0, 405.0, 421.0, 438.0];
const START_CHOICE_W: f32 = 244.0;
const START_NAMES: [&str; 6] = [
    "into_the_middle",
    "away_from_the_middle",
    "circle",
    "proportional_random",
    "random",
    "race",
];

const GAMES_PANEL_W: f32 = 76.0;
const GAMES_PANEL_H: f32 = 124.0;
const SPEED_PANEL_W: f32 = 68.0;
const SPEED_PANEL_H: f32 = 188.0;
const TEAM_PANEL_W: f32 = 48.0;
/// Difficulty list: a digit column and the level name, five 16 px rows.
const DIFFICULTY_PANEL_W: f32 = 148.0;
const DIFFICULTY_ROW_TOP: f32 = 8.0;
const DIFFICULTY_PANEL_H: f32 = DIFFICULTY_ROW_TOP + 5.0 * PICKER_ROW + 8.0;
/// The original 4-row panel was 92 px high, which clipped the 4th row (its
/// top is 38 px below the panel top and the pitch is 16 px). The port sizes
/// the panel to every team row so 1..=MAX_TEAMS all stay inside the frame.
const TEAM_PANEL_H: f32 = TEAM_ROW_TOP + MAX_TEAMS as f32 * PICKER_ROW + 8.0;

// Port-only master-volume row. It sits immediately right of
// `Background Effect` on the same row and above `Music`. The original
// `LEFT RIGHT` stereo glyphs start at x=450, so the row ends before them.
/// `Devices:` row: the free space right of `Bonus`, below the player table.
const DEVICES_X: f32 = 340.0;
const DEVICES_Y: f32 = 302.0;
const VOLUME_LABEL_X: f32 = 295.0;
const VOLUME_VALUE_X: f32 = 390.0;
const VOLUME_Y: f32 = 430.0;
const VOLUME_ROW_W: f32 = 125.0;

/// Score-limit and speed popups start 14 px below their top edge, one 16-px
/// row per choice (`prepare_deathmatchsetup_nested_10`, `prepare_deathmatchsetup_nested_11`).
const PICKER_ROW_TOP: f32 = 14.0;
const PICKER_ROW: f32 = 16.0;
const PICKER_CHOICE_DX: f32 = 16.0;
/// The original 4-team popup placed its first row 38 px below the panel top;
/// with the 14-team extension that looked like two empty rows, so the port
/// starts the list near the top instead.
const TEAM_ROW_TOP: f32 = 8.0;

const MODAL_BG: Color = Color::new(0.0, 0.0, 0.0, 1.0);
/// Original modal frames are cyan (`0x00FFFF`), verified in the live game.
const MODAL_BORDER: Color = CYAN;

/// The original `"empty"` panel material draws its 1-px cyan frame inset from
/// the quad passed to `TMenuZoznam.pridajKbox`. Live captures pin the visible rect to
/// `(x+3, y+4, w-7, h-7)`:
/// * player-kind quad `(132,58,122,94)` → visible `(135,62,115,87)`;
/// * job quad `(440,6,188,368)` → visible `(443,10,181,361)`.
fn modal_frame_rect(panel: (f32, f32, f32, f32)) -> (f32, f32, f32, f32) {
    let (x, y, w, h) = panel;
    (x + 3.0, y + 4.0, w - 7.0, h - 7.0)
}

impl Modal {
    pub fn player_type(target: ModalTarget) -> Self {
        Self::PlayerType { target }
    }

    /// Job popup anchored from the row, as if it had been opened by a click on
    /// that row. Use [`Modal::job_at`] to reproduce the original mouse-relative
    /// placement.
    pub fn job(target: ModalTarget) -> Self {
        let row_y = 98.0 + 14.0 * target.anchor_row();
        Self::job_at(target, 476.0, row_y)
    }

    /// `prepare_deathmatchsetup_nested_6, Unit1.pas 3829-3859`: panel x is fixed at 440, but y is
    /// `-(mouseY/2) + 58 + 16p`. The original divides the integer mouse Y with
    /// a signed shift, so truncate to whole pixels before halving.
    pub fn job_at(target: ModalTarget, _mouse_x: f32, mouse_y: f32) -> Self {
        let y = -((mouse_y as i32) >> 1) as f32 + 58.0 + PLAYER_TYPE_ROW * target.anchor_row();
        Self::Job {
            target,
            anchor: (JOB_PANEL_X, y),
        }
    }

    pub fn rebind(player: usize, slot: KeySlot) -> Self {
        Self::rebind_at(player, slot, 140.0, 200.0)
    }

    pub fn rebind_at(player: usize, slot: KeySlot, mouse_x: f32, mouse_y: f32) -> Self {
        // `prepare_deathmatchsetup_nested_3, Unit1.pas 3820-3827`: cursor-relative, with no screen clamping.
        Self::Rebind {
            player: player.min(MAX_PLAYERS - 1),
            slot,
            anchor: (mouse_x + REBIND_MOUSE_DX, mouse_y + REBIND_MOUSE_DY),
        }
    }

    pub fn start_position() -> Self {
        Self::StartPosition
    }

    pub fn games() -> Self {
        Self::games_at(200.0, 377.0)
    }

    pub fn games_at(mouse_x: f32, mouse_y: f32) -> Self {
        // `prepare_deathmatchsetup_nested_10, Unit1.pas 3887-3898`: cursor-relative, with no screen clamping.
        Self::Games {
            anchor: (mouse_x - 38.0, mouse_y - 46.0),
        }
    }

    pub fn speed(target: SpeedTarget) -> Self {
        let mouse_x = match target {
            SpeedTarget::Constant => 222.0,
            SpeedTarget::From => 320.0,
            SpeedTarget::To => 448.0,
        };
        Self::speed_at(target, mouse_x, 329.0)
    }

    pub fn constant_speed() -> Self {
        Self::speed(SpeedTarget::Constant)
    }

    pub fn from_speed() -> Self {
        Self::speed(SpeedTarget::From)
    }

    pub fn to_speed() -> Self {
        Self::speed(SpeedTarget::To)
    }

    pub fn speed_at(target: SpeedTarget, mouse_x: f32, mouse_y: f32) -> Self {
        // `prepare_deathmatchsetup_nested_11, Unit1.pas 3900-3915`: cursor-relative, with no screen clamping.
        Self::Speed {
            target,
            anchor: (mouse_x - 34.0, mouse_y - 62.0),
        }
    }

    pub fn team(player: usize) -> Self {
        let player = player.min(MAX_PLAYERS - 1);
        Self::team_at(player, 84.0, 105.0 + 14.0 * player as f32)
    }

    pub fn team_at(player: usize, mouse_x: f32, mouse_y: f32) -> Self {
        // `prepare_deathmatchsetup_nested_12, Unit1.pas 3917-3926`: panel at `(mouseX-24, mouseY-62)`, not `mouseY-46`.
        Self::Team {
            player: player.min(MAX_PLAYERS - 1),
            anchor: (mouse_x - 24.0, mouse_y - 62.0),
        }
    }

    /// The `Team` column header opens the same picker as a row, but applies
    /// the chosen team to every active player.
    pub fn team_all_at(mouse_x: f32, mouse_y: f32) -> Self {
        Self::TeamAll {
            anchor: (mouse_x - 24.0, mouse_y - 62.0),
        }
    }

    /// The difficulty list of a `cpu` row, centred on the clicked cell and
    /// kept inside the 640x480 frame.
    pub fn difficulty_at(player: usize, mouse_x: f32, mouse_y: f32) -> Self {
        let x = (mouse_x - DIFFICULTY_PANEL_W * 0.5).clamp(4.0, 636.0 - DIFFICULTY_PANEL_W);
        let y = (mouse_y - 30.0).clamp(4.0, 476.0 - DIFFICULTY_PANEL_H);
        Self::Difficulty {
            player: player.min(MAX_PLAYERS - 1),
            anchor: (x, y),
        }
    }

    /// A list of numbers for `list`, placed so that the row of the `current`
    /// value is under the cursor, and kept inside the 640x480 frame.
    pub fn values_at(list: ValueList, current: u8, mouse_x: f32, mouse_y: f32) -> Self {
        let h = values_panel_h(list);
        let row = list.values().iter().position(|&v| v == current).unwrap_or(0);
        let row_centre = 8.0 + PICKER_ROW * row as f32 + PICKER_ROW * 0.5;
        Self::Values {
            list,
            anchor: (
                (mouse_x - VALUES_PANEL_W * 0.5).clamp(4.0, 636.0 - VALUES_PANEL_W),
                (mouse_y - row_centre).clamp(4.0, 476.0 - h),
            ),
        }
    }

    /// Build the modal opened by a setup-screen hit. Toggle/bool/flags have no
    /// modal and return `None`. Popups that the original places at the mouse
    /// use `mouse_x`/`mouse_y`.
    pub fn from_setup_hit(hit: SetupHit, mouse_x: f32, mouse_y: f32) -> Option<Self> {
        Some(match hit {
            SetupHit::AllActive => Self::player_type(ModalTarget::All),
            SetupHit::AllTeams => Self::team_all_at(mouse_x, mouse_y),
            SetupHit::Active(index) => Self::player_type(ModalTarget::Player(index)),
            SetupHit::AllJobs => Self::job_at(ModalTarget::All, mouse_x, mouse_y),
            SetupHit::Job(index) => Self::job_at(ModalTarget::Player(index), mouse_x, mouse_y),
            SetupHit::LeftKey(index) => Self::rebind_at(index, KeySlot::Left, mouse_x, mouse_y),
            SetupHit::RightKey(index) => Self::rebind_at(index, KeySlot::Right, mouse_x, mouse_y),
            SetupHit::FireKey(index) => Self::rebind_at(index, KeySlot::Fire, mouse_x, mouse_y),
            SetupHit::StartPosition => Self::start_position(),
            SetupHit::Games => Self::games_at(mouse_x, mouse_y),
            SetupHit::ConstantSpeed => Self::speed_at(SpeedTarget::Constant, mouse_x, mouse_y),
            SetupHit::FromSpeed => Self::speed_at(SpeedTarget::From, mouse_x, mouse_y),
            SetupHit::ToSpeed => Self::speed_at(SpeedTarget::To, mouse_x, mouse_y),
            SetupHit::Team(index) => Self::team_at(index, mouse_x, mouse_y),
            _ => return None,
        })
    }

    /// Target player record for the player-type and job popups.
    pub fn target(self) -> Option<ModalTarget> {
        match self {
            Self::PlayerType { target } | Self::Job { target, .. } => Some(target),
            _ => None,
        }
    }

    /// Player index for the team picker and key rebinding.
    pub fn player(self) -> Option<usize> {
        match self {
            Self::Rebind { player, .. }
            | Self::Team { player, .. }
            | Self::Difficulty { player, .. } => Some(player),
            _ => None,
        }
    }

    pub fn speed_target(self) -> Option<SpeedTarget> {
        match self {
            Self::Speed { target, .. } => Some(target),
            _ => None,
        }
    }

    /// Rebinding target (player, slot), when this is a rebind modal.
    pub fn key_slot(self) -> Option<(usize, KeySlot)> {
        match self {
            Self::Rebind { player, slot, .. } => Some((player, slot)),
            _ => None,
        }
    }

    /// Panel rectangle in 640x480 coordinates.
    pub fn panel_rect(self) -> (f32, f32, f32, f32) {
        match self {
            Self::PlayerType { target } => (
                PLAYER_TYPE_PANEL_X,
                player_type_panel_y(target),
                PLAYER_TYPE_PANEL_W,
                PLAYER_TYPE_PANEL_H,
            ),
            Self::Job { anchor, .. } => (anchor.0, anchor.1, JOB_PANEL_W, JOB_PANEL_H),
            Self::Rebind { anchor, .. } => (anchor.0, anchor.1, REBIND_PANEL_W, REBIND_PANEL_H),
            Self::StartPosition => START_PANEL,
            Self::Games { anchor } => (anchor.0, anchor.1, GAMES_PANEL_W, GAMES_PANEL_H),
            Self::Speed { anchor, .. } => (anchor.0, anchor.1, SPEED_PANEL_W, SPEED_PANEL_H),
            Self::Team { anchor, .. } | Self::TeamAll { anchor } => {
                (anchor.0, anchor.1, TEAM_PANEL_W, TEAM_PANEL_H)
            }
            Self::Difficulty { anchor, .. } => {
                (anchor.0, anchor.1, DIFFICULTY_PANEL_W, DIFFICULTY_PANEL_H)
            }
            Self::Values { list, anchor } => {
                (anchor.0, anchor.1, VALUES_PANEL_W, values_panel_h(list))
            }
        }
    }

    fn player_type_choice_rect(self, index: usize) -> (f32, f32, f32, f32) {
        let target = match self {
            Self::PlayerType { target } => target,
            _ => ModalTarget::All,
        };
        let panel_y = player_type_panel_y(target);
        (
            PLAYER_TYPE_CHOICE_X,
            panel_y + PLAYER_TYPE_CHOICE_Y + PLAYER_TYPE_ROW * index as f32,
            PLAYER_TYPE_ROW_W,
            PLAYER_TYPE_ROW,
        )
    }

    fn job_choice_rect(self, index: usize) -> (f32, f32, f32, f32) {
        let (_, py, _, _) = self.panel_rect();
        (
            JOB_CHOICE_X,
            py + JOB_CHOICE_TOP + JOB_ROW * index as f32,
            JOB_ROW_W,
            JOB_ROW,
        )
    }

    fn picker_choice_rect(anchor: (f32, f32), index: usize, row_w: f32) -> (f32, f32, f32, f32) {
        (
            anchor.0 + PICKER_CHOICE_DX,
            anchor.1 + PICKER_ROW_TOP + PICKER_ROW * index as f32,
            row_w,
            PICKER_ROW,
        )
    }

    fn start_choice_rect(index: usize) -> (f32, f32, f32, f32) {
        (
            START_CHOICE_X,
            START_CHOICE_Y[index.min(5)],
            START_CHOICE_W,
            PICKER_ROW,
        )
    }

    fn difficulty_choice_rect(anchor: (f32, f32), index: usize) -> (f32, f32, f32, f32) {
        (
            anchor.0 + 8.0,
            anchor.1 + DIFFICULTY_ROW_TOP + PICKER_ROW * index as f32,
            DIFFICULTY_PANEL_W - 16.0,
            PICKER_ROW,
        )
    }

    fn team_choice_rect(anchor: (f32, f32), index: usize) -> (f32, f32, f32, f32) {
        (
            // `prepare_deathmatchsetup_nested_12, Unit1.pas 3922-3924`: rows are `mouseX-8`, i.e. 16 px inside the
            // panel, and start 38 px below its top.
            anchor.0 + PICKER_CHOICE_DX,
            anchor.1 + TEAM_ROW_TOP + PICKER_ROW * index as f32,
            TEAM_PANEL_W - 16.0,
            PICKER_ROW,
        )
    }

    /// Map a mouse position to the selected choice. Clicks that hit no choice
    /// (including the panel padding) return [`ModalChoice::Cancel`].
    pub fn modal_hit(&self, mx: f32, my: f32) -> Option<ModalChoice> {
        match *self {
            Self::PlayerType { target } => {
                // `ProcessGamestate, Unit1.pas 4868-5109`: the visible row order is human, off,
                // cpuiq0, cpuiq10, then the port-only cpusmart. This is intentionally not the value order.
                const KINDS: [PlayerKind; PLAYER_TYPE_ROWS.len()] = PLAYER_TYPE_ROWS;
                for (index, kind) in KINDS.iter().enumerate() {
                    if hit(self.player_type_choice_rect(index), mx, my) {
                        return Some(ModalChoice::PlayerKind(target, *kind));
                    }
                }
            }
            Self::Job { target, .. } => {
                for (index, job) in Job::MENU_ORDER.iter().enumerate() {
                    if hit(self.job_choice_rect(index), mx, my) {
                        return Some(ModalChoice::Job(target, *job));
                    }
                }
            }
            Self::Rebind { .. } => {
                // Any click cancels; the key itself arrives through the
                // keyboard, exactly like the original state 0x2d–0x2f.
            }
            Self::StartPosition => {
                for index in 0..6 {
                    if hit(Self::start_choice_rect(index), mx, my) {
                        return Some(ModalChoice::StartPosition(index as u8));
                    }
                }
            }
            Self::Games { anchor } => {
                for index in 0..GAME_COUNT_OPTIONS.len() {
                    if hit(
                        Self::picker_choice_rect(anchor, index, GAMES_PANEL_W - 24.0),
                        mx,
                        my,
                    ) {
                        return Some(ModalChoice::Games(index as u8));
                    }
                }
            }
            Self::Speed { target, anchor } => {
                for index in 0..SPEED_OPTIONS.len() {
                    if hit(
                        Self::picker_choice_rect(anchor, index, SPEED_PANEL_W - 24.0),
                        mx,
                        my,
                    ) {
                        return Some(ModalChoice::Speed(target, index as u8));
                    }
                }
            }
            Self::Team { player, anchor } => {
                for index in 0..MAX_TEAMS {
                    if hit(Self::team_choice_rect(anchor, index), mx, my) {
                        return Some(ModalChoice::Team(player, index as u8 + 1));
                    }
                }
            }
            Self::TeamAll { anchor } => {
                for index in 0..MAX_TEAMS {
                    if hit(Self::team_choice_rect(anchor, index), mx, my) {
                        return Some(ModalChoice::TeamAll(index as u8 + 1));
                    }
                }
            }
            Self::Difficulty { player, anchor } => {
                for index in 0..5 {
                    if hit(Self::difficulty_choice_rect(anchor, index), mx, my) {
                        return Some(ModalChoice::Difficulty(player, index as u8 + 1));
                    }
                }
            }
            Self::Values { list, anchor } => {
                for (index, &value) in list.values().iter().enumerate() {
                    let rect = (
                        anchor.0 + 8.0,
                        anchor.1 + 8.0 + PICKER_ROW * index as f32,
                        VALUES_PANEL_W - 16.0,
                        PICKER_ROW,
                    );
                    if hit(rect, mx, my) {
                        return Some(ModalChoice::Value(list, value));
                    }
                }
            }
        }
        Some(ModalChoice::Cancel)
    }

    /// Backwards-friendly alias used by callers that read the API description.
    pub fn hit(&self, mx: f32, my: f32) -> Option<ModalChoice> {
        self.modal_hit(mx, my)
    }

    /// Draw the modal background and its options. The current value(s) are
    /// highlighted in yellow; the choice under the mouse grows with the same
    /// per-frame hover scale as the menu/setup items.
    pub fn draw_modal(
        &self,
        font: &Font,
        sizes: &LabelSizes,
        settings: &Settings,
        mouse: (f32, f32),
        hover: &HoverState<ModalChoice>,
        previews: &PreviewAssets,
    ) {
        let (px, py, pw, ph) = self.panel_rect();
        draw_rectangle(px, py, pw, ph, MODAL_BG);
        // Explicit 1-px edges. `draw_rectangle_lines` was leaving the left
        // edge invisible in this render path; the original frame is a full
        // cyan rectangle, inset from the panel quad by the `empty` material's
        // margin (see `modal_frame_rect`).
        let (fx, fy, fw, fh) = modal_frame_rect((px, py, pw, ph));
        draw_rectangle(fx, fy, fw, 1.0, MODAL_BORDER);
        draw_rectangle(fx, fy + fh - 1.0, fw, 1.0, MODAL_BORDER);
        draw_rectangle(fx, fy, 1.0, fh, MODAL_BORDER);
        draw_rectangle(fx + fw - 1.0, fy, 1.0, fh, MODAL_BORDER);

        let hovered_choice = self.modal_hit(mouse.0, mouse.1);
        let choice_scale = |choice: ModalChoice| {
            if hovered_choice == Some(choice) {
                hover.get(choice)
            } else {
                1.0
            }
        };

        match *self {
            Self::PlayerType { target } => {
                // `ProcessGamestate, Unit1.pas 4868-5109`: the visible row order is human, off,
                // cpuiq0, cpuiq10, then the port-only cpusmart. This is intentionally not the value order.
                const KINDS: [PlayerKind; PLAYER_TYPE_ROWS.len()] = PLAYER_TYPE_ROWS;
                for (index, kind) in KINDS.iter().enumerate() {
                    let (x, y, _, _) = self.player_type_choice_rect(index);
                    // The original does not recolour the current value.
                    let color = MENU_COLOR;
                    label_scaled_from_centre(
                        font,
                        sizes,
                        kind.label(),
                        x,
                        y,
                        1.0,
                        choice_scale(ModalChoice::PlayerKind(target, *kind)),
                        color,
                    );
                }
            }
            Self::Job { target, .. } => {
                for (index, job) in Job::MENU_ORDER.iter().enumerate() {
                    let (x, y, _, _) = self.job_choice_rect(index);
                    // The original draws the `Random` row green and every
                    // other job cyan; this is a special option, not the
                    // current-value highlight.
                    let color = if *job == Job::Random {
                        RANDOM_GREEN
                    } else {
                        MENU_COLOR
                    };
                    label_scaled_from_centre(
                        font,
                        sizes,
                        job.label(),
                        x,
                        y,
                        1.0,
                        choice_scale(ModalChoice::Job(target, *job)),
                        color,
                    );
                }

                // Port-only ability preview: the highlighted job, or the
                // player's current job while no row is hovered.
                let preview_job = match hovered_choice {
                    Some(ModalChoice::Job(_, job)) => job,
                    _ => match target {
                        ModalTarget::Player(index) => {
                            settings.players[index.min(MAX_PLAYERS - 1)].job()
                        }
                        ModalTarget::All => settings
                            .players
                            .iter()
                            .find(|player| player.kind.is_active())
                            .map(|player| player.job())
                            .unwrap_or(Job::Random),
                    },
                };
                draw_job_preview(font, sizes, previews, preview_job);
            }
            Self::Rebind { .. } => {
                label(
                    font,
                    sizes,
                    "press_a_key",
                    px + 16.0,
                    py + PICKER_ROW_TOP,
                    1.0,
                    YELLOW,
                );
                if let Self::Rebind { slot, .. } = self {
                    let name = match slot {
                        KeySlot::Left => "left",
                        KeySlot::Right => "right",
                        KeySlot::Fire => "fire",
                    };
                    label(
                        font,
                        sizes,
                        name,
                        px + 16.0,
                        py + PICKER_ROW_TOP + 20.0,
                        1.0,
                        WHITE,
                    );
                }
            }
            Self::StartPosition => {
                for (index, name) in START_NAMES.iter().enumerate() {
                    let (x, y, _, _) = Self::start_choice_rect(index);
                    let color = MENU_COLOR;
                    label_scaled_from_centre(
                        font,
                        sizes,
                        name,
                        x,
                        y,
                        1.0,
                        choice_scale(ModalChoice::StartPosition(index as u8)),
                        color,
                    );
                }
                // `ProcessGamestate, Unit1.pas 5315-5385`: draw a 64x64 diagram only while the
                // mouse is over one of the six rows. The original placed it
                // at y=298; the user wants it level with the selection panel,
                // so the port centers it vertically beside the panel instead.
                if let Some(ModalChoice::StartPosition(index)) = hovered_choice {
                    if let Some(current) = START_NAMES.get(index as usize).copied() {
                        let preview = format!("{current}_pic");
                        if !font.draw_label_sized(
                            &preview,
                            START_PREVIEW_X,
                            START_PREVIEW_Y,
                            START_PREVIEW_SIZE,
                            START_PREVIEW_SIZE,
                            WHITE,
                        ) {
                            draw_frame(
                                START_PREVIEW_X,
                                START_PREVIEW_Y,
                                START_PREVIEW_SIZE,
                                START_PREVIEW_SIZE,
                                1.0,
                                MODAL_BORDER,
                            );
                        }
                    }
                }
            }
            Self::Games { anchor } => {
                for (index, games) in GAME_COUNT_OPTIONS.iter().enumerate() {
                    let (x, y, _, _) =
                        Self::picker_choice_rect(anchor, index, GAMES_PANEL_W - 24.0);
                    let color = MENU_COLOR;
                    label_scaled_from_centre(
                        font,
                        sizes,
                        &format!("{games}b"),
                        x,
                        y,
                        1.0,
                        choice_scale(ModalChoice::Games(index as u8)),
                        color,
                    );
                }
            }
            Self::Speed { target, anchor } => {
                for (index, speed) in SPEED_OPTIONS.iter().enumerate() {
                    let (x, y, _, _) =
                        Self::picker_choice_rect(anchor, index, SPEED_PANEL_W - 24.0);
                    let color = MENU_COLOR;
                    label_scaled_from_centre(
                        font,
                        sizes,
                        &format!("{speed}b"),
                        x,
                        y,
                        1.0,
                        choice_scale(ModalChoice::Speed(target, index as u8)),
                        color,
                    );
                }
            }
            Self::Team { player, anchor } => {
                for team in 1..=MAX_TEAMS as u8 {
                    // The original `1c`..`4c` materials are just cyan digits;
                    // the `c` is a material-name suffix, not a glyph. Use the
                    // plain number so 10..=14 look identical to 1..=9.
                    let name = team.to_string();
                    let (_, y, _, _) = Self::team_choice_rect(anchor, team as usize - 1);
                    // Center every row in the panel. The dynamic font is wider
                    // than the original narrow sprites, so left alignment
                    // pushed the wider values to the edge.
                    let base_w = sizes.get(&name).map(|(w, _)| w).unwrap_or(24.0);
                    label_scaled_from_centre(
                        font,
                        sizes,
                        &name,
                        anchor.0 + TEAM_PANEL_W * 0.5 - base_w * 0.5,
                        y,
                        1.0,
                        choice_scale(ModalChoice::Team(player, team)),
                        CYAN,
                    );
                }
            }
            Self::TeamAll { anchor } => {
                for team in 1..=MAX_TEAMS as u8 {
                    let name = team.to_string();
                    let (_, y, _, _) = Self::team_choice_rect(anchor, team as usize - 1);
                    let base_w = sizes.get(&name).map(|(w, _)| w).unwrap_or(24.0);
                    label_scaled_from_centre(
                        font,
                        sizes,
                        &name,
                        anchor.0 + TEAM_PANEL_W * 0.5 - base_w * 0.5,
                        y,
                        1.0,
                        choice_scale(ModalChoice::TeamAll(team)),
                        CYAN,
                    );
                }
            }
            Self::Values { list, anchor } => {
                let current = list.current(settings);
                for (index, &value) in list.values().iter().enumerate() {
                    let y = anchor.1 + 8.0 + PICKER_ROW * index as f32;
                    let scale = choice_scale(ModalChoice::Value(list, value));
                    let color = if value == current { YELLOW } else { CYAN };
                    let text = list.label(value);
                    let (fx, _, fw, _) = modal_frame_rect(self.panel_rect());
                    let (tw, _) = label_size(font, sizes, &text);
                    label_scaled_from_centre(
                        font,
                        sizes,
                        &text,
                        fx + (fw - tw) * 0.5,
                        y,
                        1.0,
                        scale,
                        color,
                    );
                }
            }
            Self::Difficulty { player, anchor } => {
                for level in CpuStyle::MIN_DIFFICULTY..=CpuStyle::MAX_DIFFICULTY {
                    let (x, y, _, _) = Self::difficulty_choice_rect(anchor, level as usize - 1);
                    let scale = choice_scale(ModalChoice::Difficulty(player, level));
                    let digit = level.to_string();
                    label_scaled_from_centre(font, sizes, &digit, x, y, 1.0, scale, CYAN);
                    let name = CpuStyle::new(Personality::Balanced, level).difficulty_label();
                    label_scaled_from_centre(font, sizes, name, x + 30.0, y, 1.0, scale, CYAN);
                }
            }
        }
    }
}

/// Free-function forms of the modal API, mirroring the spec wording.
pub fn draw_modal(
    modal: &Modal,
    font: &Font,
    sizes: &LabelSizes,
    settings: &Settings,
    mouse: (f32, f32),
    hover: &HoverState<ModalChoice>,
    previews: &PreviewAssets,
) {
    modal.draw_modal(font, sizes, settings, mouse, hover, previews);
}

pub fn modal_hit(modal: &Modal, mx: f32, my: f32) -> Option<ModalChoice> {
    modal.modal_hit(mx, my)
}

/// Rectangle outline of `thickness` px inside `(x, y, w, h)`.
/// `draw_rectangle_lines` loses its left and bottom edges on this render
/// target, so the edges are drawn as four filled rectangles.
pub fn draw_frame(x: f32, y: f32, w: f32, h: f32, thickness: f32, color: Color) {
    draw_rectangle(x, y, w, thickness, color);
    draw_rectangle(x, y + h - thickness, w, thickness, color);
    draw_rectangle(x, y, thickness, h, color);
    draw_rectangle(x + w - thickness, y, thickness, h, color);
}

pub fn about(font: &Font, sizes: &LabelSizes) {
    draw_rectangle(60.0, 26.0, 520.0, 344.0, Color::new(0.0, 0.0, 0.0, 1.0));
    if !font.draw_label_sized("about_pic", 64.0, 30.0, 512.0, 336.0, WHITE) {
        label(font, sizes, "about", 280.0, 180.0, 2.0, MENU_COLOR);
    }
    // Port-only credit line, centred under the picture.
    let text = "fezjo has the right to be player 1 (green)";
    let scale = 0.8;
    let width = font.measure_text_dyn(text, scale);
    font.draw_text_dyn(
        text,
        320.0 - width / 2.0,
        380.0,
        scale,
        Color::new(0.35, 0.9, 0.47, 1.0),
    );
}

#[cfg(test)]
mod tests {
    use super::*;

    fn test_sizes() -> LabelSizes {
        LabelSizes::from_entries([
            ("on", (30.0, 16.0)),
            ("off", (40.0, 16.0)),
            ("constant", (86.0, 16.0)),
            ("50b", (23.0, 14.0)),
            ("leftright", (56.0, 32.0)),
            ("show", (54.0, 16.0)),
            ("circle", (60.0, 16.0)),
        ])
    }

    #[test]
    fn hover_grows_multiplicatively_to_the_official_cap() {
        let mut hover = HoverState::<u8>::new();
        hover.update(Some(1), 0.1);
        assert!((hover.get(1) - 1.03).abs() < 1e-6);
        for _ in 0..100 {
            hover.update(Some(1), 0.1);
        }
        assert!((hover.get(1) - HOVER_MAX).abs() < 1e-6);
    }

    #[test]
    fn hover_shrinks_back_to_natural_size_from_its_current_scale() {
        let mut hover = HoverState::<u8>::new();
        for _ in 0..100 {
            hover.update(Some(1), 0.1);
        }
        assert!((hover.get(1) - HOVER_MAX).abs() < 1e-6);
        hover.update(None, 0.1);
        assert!((hover.get(1) - 1.05 * 0.97).abs() < 1e-5);
        for _ in 0..200 {
            hover.update(None, 0.1);
        }
        assert!((hover.get(1) - 1.0).abs() < 1e-6);
    }

    #[test]
    fn switching_hover_starts_the_new_item_at_natural_size() {
        let mut hover = HoverState::<u8>::new();
        hover.update(Some(1), 0.1);
        hover.update(Some(2), 0.1);
        assert!((hover.get(1) - 1.0).abs() < 1e-6);
        assert!((hover.get(2) - 1.03).abs() < 1e-6);
    }

    #[test]
    fn modal_frame_is_inset_like_the_original_empty_material() {
        // Measured from original captures: player-kind modal at p=0 and the
        // job modal opened at quad y=6.
        assert_eq!(
            modal_frame_rect((132.0, 58.0, 122.0, 94.0)),
            (135.0, 62.0, 115.0, 87.0)
        );
        assert_eq!(
            modal_frame_rect((440.0, 6.0, 188.0, 368.0)),
            (443.0, 10.0, 181.0, 361.0)
        );
    }

    #[test]
    fn player_type_modal_matches_original_geometry_and_row_order() {
        let modal = Modal::player_type(ModalTarget::Player(0));
        assert_eq!(modal.panel_rect(), (132.0, 58.0, 122.0, 110.0));

        // Rows start 16 px below the panel and are ordered human, off,
        // cpuiq0, cpuiq10, then the port-only cpu (`ProcessGamestate, Unit1.pas 4868-5109`).
        for (row, kind) in PLAYER_TYPE_ROWS.into_iter().enumerate() {
            let y = 58.0 + 16.0 + 16.0 * row as f32 + 8.0;
            assert_eq!(
                modal.modal_hit(150.0, y),
                Some(ModalChoice::PlayerKind(ModalTarget::Player(0), kind))
            );
        }
        assert_eq!(modal.modal_hit(10.0, 10.0), Some(ModalChoice::Cancel));
    }

    #[test]
    fn player_type_modal_for_all_uses_header_anchor() {
        let modal = Modal::player_type(ModalTarget::All);
        assert_eq!(modal.panel_rect(), (132.0, 42.0, 122.0, 110.0));
        assert_eq!(
            modal.modal_hit(150.0, 66.0),
            Some(ModalChoice::PlayerKind(ModalTarget::All, PlayerKind::Human))
        );
        assert_eq!(
            modal.modal_hit(150.0, 82.0),
            Some(ModalChoice::PlayerKind(ModalTarget::All, PlayerKind::Off))
        );
    }

    #[test]
    fn job_menu_order_matches_the_requested_ability_order() {
        assert_eq!(
            Job::MENU_ORDER,
            [
                Job::Killer,
                Job::Shooter,
                Job::LaserShooter,
                Job::Infernal,
                Job::RocketLauncher,
                Job::AtomicBomber,
                Job::Repeller,
                Job::Teleporter,
                Job::Traveller,
                Job::Warper,
                Job::Speeder,
                Job::Stopper,
                Job::Pauser,
                Job::VirusInfester,
                Job::VirusController,
                Job::Multiplier,
                Job::Reproducer,
                Job::Reverser,
                Job::Erector,
                Job::Thicker,
                Job::Random,
            ]
        );
    }

    #[test]
    fn job_modal_maps_first_and_last_jobs_and_random() {
        // `prepare_deathmatchsetup_nested_6, Unit1.pas 3829-3859`: y = -(mouseY/2) + 58 + 16p.
        let modal = Modal::job_at(ModalTarget::Player(0), 476.0, 98.0);
        assert_eq!(modal.panel_rect(), (440.0, 9.0, 188.0, 368.0));

        // First row is 16 px below the panel top. The user-requested order
        // starts with Killer and ends with Random.
        assert_eq!(
            modal.modal_hit(460.0, 9.0 + 16.0 + 8.0),
            Some(ModalChoice::Job(ModalTarget::Player(0), Job::Killer))
        );
        let traveller_row = Job::MENU_ORDER
            .iter()
            .position(|job| *job == Job::Traveller)
            .unwrap() as f32;
        assert_eq!(
            modal.modal_hit(460.0, 9.0 + 16.0 + 16.0 * traveller_row + 8.0),
            Some(ModalChoice::Job(ModalTarget::Player(0), Job::Traveller))
        );
        assert_eq!(
            modal.modal_hit(460.0, 9.0 + 16.0 + 320.0 + 8.0),
            Some(ModalChoice::Job(ModalTarget::Player(0), Job::Random))
        );
        assert_eq!(modal.modal_hit(430.0, 76.0), Some(ModalChoice::Cancel));
    }

    #[test]
    fn job_modal_follows_mouse_y_without_clamping() {
        let modal = Modal::job_at(ModalTarget::Player(11), 476.0, 280.0);
        // -(280/2) + 58 + 16*11 = 94.
        assert_eq!(modal.panel_rect(), (440.0, 94.0, 188.0, 368.0));
        assert_eq!(
            modal.modal_hit(460.0, 94.0 + 16.0 + 320.0 + 8.0),
            Some(ModalChoice::Job(ModalTarget::Player(11), Job::Random))
        );

        // The original never clamps popups; a click near the bottom of the
        // screen puts the player-0 panel above the frame.
        let high = Modal::job_at(ModalTarget::Player(0), 476.0, 460.0);
        assert_eq!(high.panel_rect().1, -172.0);
    }

    #[test]
    fn starting_position_modal_uses_spec_coordinates() {
        let modal = Modal::start_position();
        assert_eq!(modal.panel_rect(), (206.0, 341.0, 260.0, 128.0));

        let points = [
            (360.0, 0u8),
            (376.0, 1),
            (392.0, 2),
            (408.0, 3),
            (424.0, 4),
            (440.0, 5),
        ];
        for (y, expected) in points {
            assert_eq!(
                modal.modal_hit(230.0, y),
                Some(ModalChoice::StartPosition(expected))
            );
        }
        assert_eq!(modal.modal_hit(500.0, 360.0), Some(ModalChoice::Cancel));
    }

    #[test]
    fn games_and_speed_pickers_map_indices() {
        let games = Modal::games();
        assert_eq!(games.panel_rect(), (162.0, 331.0, 76.0, 124.0));
        assert_eq!(games.modal_hit(180.0, 353.0), Some(ModalChoice::Games(0)));
        assert_eq!(games.modal_hit(180.0, 433.0), Some(ModalChoice::Games(5)));
        assert_eq!(games.modal_hit(10.0, 10.0), Some(ModalChoice::Cancel));

        let speed = Modal::from_speed();
        assert_eq!(speed.panel_rect(), (286.0, 267.0, 68.0, 188.0));
        assert_eq!(speed.speed_target(), Some(SpeedTarget::From));
        assert_eq!(
            speed.modal_hit(304.0, 289.0),
            Some(ModalChoice::Speed(SpeedTarget::From, 0))
        );
        assert_eq!(
            speed.modal_hit(304.0, 433.0),
            Some(ModalChoice::Speed(SpeedTarget::From, 9))
        );
    }

    #[test]
    fn team_picker_uses_mouse_relative_original_geometry() {
        // `prepare_deathmatchsetup_nested_12, Unit1.pas 3917-3926`: panel `(mouseX-24, mouseY-62)`, rows
        // `(mouseX-8, mouseY-24+16k)`, i.e. +38 from the panel top.
        let modal = Modal::team_at(2, 100.0, 200.0);
        assert_eq!(modal.player(), Some(2));
        let (px, py, pw, ph) = modal.panel_rect();
        assert_eq!((px, py, pw), (76.0, 138.0, 48.0));
        for (index, team) in (1u8..=MAX_TEAMS as u8).enumerate() {
            let y = py + TEAM_ROW_TOP + 16.0 * index as f32 + 8.0;
            assert!(
                y + 8.0 <= py + ph,
                "team {team} row must stay inside the panel"
            );
            assert_eq!(
                modal.modal_hit(76.0 + 16.0 + 8.0, y),
                Some(ModalChoice::Team(2, team))
            );
        }
        assert_eq!(modal.modal_hit(10.0, 10.0), Some(ModalChoice::Cancel));
    }

    #[test]
    fn rebind_modal_only_cancels_and_exposes_slot() {
        let modal = Modal::rebind(3, KeySlot::Left);
        assert_eq!(modal.key_slot(), Some((3, KeySlot::Left)));
        assert_eq!(modal.panel_rect(), (71.0, 218.0, 138.0, 66.0));
        assert_eq!(modal.modal_hit(80.0, 230.0), Some(ModalChoice::Cancel));
        assert_eq!(modal.modal_hit(0.0, 0.0), Some(ModalChoice::Cancel));
        assert!(ModalChoice::Cancel.is_cancel());
    }

    #[test]
    fn speed_constructor_selects_the_right_index_field() {
        assert_eq!(
            Modal::constant_speed().speed_target(),
            Some(SpeedTarget::Constant)
        );
        assert_eq!(Modal::from_speed().speed_target(), Some(SpeedTarget::From));
        assert_eq!(Modal::to_speed().speed_target(), Some(SpeedTarget::To));
    }

    #[test]
    fn setup_audio_hitboxes_match_the_drawn_labels_and_values() {
        let setup = SetupScreen::new();
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 30.0, 460.0),
            Some(SetupHit::Sounds)
        );
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 180.0, 460.0),
            Some(SetupHit::Speech)
        );
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 260.0, 460.0),
            Some(SetupHit::Speech)
        );
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 320.0, 460.0),
            Some(SetupHit::Music)
        );
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 400.0, 460.0),
            Some(SetupHit::Music)
        );
        // Volume moved right of `Background Effect`, above `Music`, and left
        // of the stereo glyphs.
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 310.0, 438.0),
            Some(SetupHit::Volume)
        );
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 430.0, 438.0),
            Some(SetupHit::Volume)
        );
        // The background-effect and volume hit boxes do not overlap.
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 250.0, 438.0),
            Some(SetupHit::Background)
        );
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 500.0, 445.0),
            Some(SetupHit::Stereo)
        );
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 600.0, 460.0),
            Some(SetupHit::Back)
        );
    }

    #[test]
    fn online_lobby_only_reacts_to_what_this_computer_may_change() {
        let mut roster: [RowOwner; MAX_PLAYERS] = std::array::from_fn(|_| RowOwner::Free);
        roster[1] = RowOwner::Mine;
        roster[2] = RowOwner::Other {
            name: "host".into(),
            team: 1,
            job: "killer".into(),
            cpu: None,
        };
        // Free colour: can be claimed, nothing else.
        assert!(online_hit_allowed(SetupHit::Active(0), &roster, false));
        assert!(!online_hit_allowed(SetupHit::Job(0), &roster, false));
        // Own colour: release, team, job, keys.
        assert!(online_hit_allowed(SetupHit::Active(1), &roster, false));
        assert!(online_hit_allowed(SetupHit::Team(1), &roster, false));
        assert!(online_hit_allowed(SetupHit::LeftKey(1), &roster, false));
        // Another computer's colour is read-only.
        assert!(!online_hit_allowed(SetupHit::Active(2), &roster, true));
        assert!(!online_hit_allowed(SetupHit::Job(2), &roster, true));
        // Rules and bulk header buttons: host only / never.
        assert!(!online_hit_allowed(SetupHit::Bonus, &roster, false));
        assert!(online_hit_allowed(SetupHit::Bonus, &roster, true));
        assert!(!online_hit_allowed(SetupHit::AllActive, &roster, true));
        assert!(online_hit_allowed(SetupHit::Volume, &roster, false));
        assert!(!online_hit_allowed(SetupHit::PerKeyboard, &roster, true));
    }

    #[test]
    fn bottom_values_are_hit_at_their_own_position_and_size() {
        let setup = SetupScreen::new();
        let sizes = test_sizes();
        let mut settings = Settings::default();
        // Bonus is the value at x = 100 (30 wide when on, 40 when off), not the word.
        assert_eq!(
            setup.hit_test(&settings, &sizes, 120.0, 308.0),
            Some(SetupHit::Bonus)
        );
        assert_eq!(setup.hit_test(&settings, &sizes, 135.0, 308.0), None);
        settings.bonuses = false;
        assert_eq!(
            setup.hit_test(&settings, &sizes, 135.0, 308.0),
            Some(SetupHit::Bonus)
        );
        assert_eq!(setup.hit_test(&settings, &sizes, 60.0, 308.0), None);
        assert_eq!(
            setup.hit_test(&settings, &sizes, 230.0, 335.0),
            Some(SetupHit::ConstantSpeed)
        );
    }

    #[test]
    fn value_items_are_scale_one_and_stereo_glyphs_scale_1_1() {
        let values = bottom_values(&Settings::default());
        assert!(values
            .iter()
            .all(|v| (v.4 == 1.0) != (v.0 == SetupHit::Stereo)));
    }

    #[test]
    fn setup_hits_open_the_expected_modal() {
        assert_eq!(
            Modal::from_setup_hit(SetupHit::Active(4), 0.0, 0.0),
            Some(Modal::player_type(ModalTarget::Player(4)))
        );
        assert_eq!(
            Modal::from_setup_hit(SetupHit::AllJobs, 476.0, 78.0),
            Some(Modal::job_at(ModalTarget::All, 476.0, 78.0))
        );
        assert!(matches!(
            Modal::from_setup_hit(SetupHit::AllTeams, 84.0, 78.0),
            Some(Modal::TeamAll { .. })
        ));
        assert!(matches!(
            Modal::from_setup_hit(SetupHit::LeftKey(2), 100.0, 100.0),
            Some(Modal::Rebind {
                player: 2,
                slot: KeySlot::Left,
                ..
            })
        ));
        assert!(matches!(
            Modal::from_setup_hit(SetupHit::FromSpeed, 100.0, 100.0),
            Some(Modal::Speed {
                target: SpeedTarget::From,
                ..
            })
        ));
        assert_eq!(Modal::from_setup_hit(SetupHit::Back, 0.0, 0.0), None);
        assert_eq!(Modal::from_setup_hit(SetupHit::Bonus, 0.0, 0.0), None);
    }

    #[test]
    fn choices_apply_to_settings() {
        let mut settings = Settings::default();

        assert!(
            ModalChoice::PlayerKind(ModalTarget::Player(3), PlayerKind::Human).apply(&mut settings)
        );
        assert_eq!(settings.players[3].kind, PlayerKind::Human);
        assert_eq!(settings.players[2].kind, PlayerKind::Off);

        assert!(ModalChoice::Job(ModalTarget::All, Job::Random).apply(&mut settings));
        assert!(settings.players.iter().all(|player| player.job == 0xff));

        assert!(ModalChoice::Speed(SpeedTarget::To, 9).apply(&mut settings));
        assert_eq!(settings.to_speed_index, 9);
        assert!(!ModalChoice::Cancel.apply(&mut settings));

        // More than the original four teams.
        assert!(ModalChoice::Team(1, MAX_TEAMS as u8).apply(&mut settings));
        assert_eq!(settings.players[1].team, MAX_TEAMS as u8);

        // The header picker writes to every active player.
        assert!(ModalChoice::TeamAll(4).apply(&mut settings));
        assert_eq!(settings.players[0].team, 4);
        assert_eq!(settings.players[1].team, 4);
    }

    #[test]
    fn the_difficulty_list_picks_a_level_and_the_slot_remembers_its_style() {
        let mut settings = Settings::default();
        let cpu = |level| ModalChoice::PlayerKind(ModalTarget::Player(2), level);
        assert!(cpu(PlayerKind::Cpu).apply(&mut settings));
        assert_eq!(settings.players[2].cpu_style().difficulty, 5, "default");

        // The list: a click on each row picks that level.
        let list = Modal::difficulty_at(2, 330.0, 140.0);
        let (px, py, _, _) = list.panel_rect();
        for level in 1..=5u8 {
            let y = py + DIFFICULTY_ROW_TOP + PICKER_ROW * f32::from(level - 1) + 8.0;
            assert_eq!(
                list.modal_hit(px + 40.0, y),
                Some(ModalChoice::Difficulty(2, level))
            );
        }
        assert_eq!(list.modal_hit(px - 5.0, py), Some(ModalChoice::Cancel));
        assert!(ModalChoice::Difficulty(2, 5).apply(&mut settings));
        assert!(!ModalChoice::Difficulty(2, 6).apply(&mut settings));
        assert_eq!(settings.players[2].cpu_style().difficulty, 5);

        // A personality change keeps the level, and the other way round.
        let style = settings.players[2].cpu_style();
        settings.players[2].set_cpu_style(CpuStyle::new(style.personality.next(), 4));
        assert_eq!(settings.players[2].cpu_style().difficulty, 4);

        // cpu -> human -> cpu: the slot is back on the same style.
        let before = settings.players[2].cpu_style();
        assert!(cpu(PlayerKind::Human).apply(&mut settings));
        assert_eq!(settings.players[2].kind, PlayerKind::Human);
        assert!(cpu(PlayerKind::Cpu).apply(&mut settings));
        assert_eq!(settings.players[2].cpu_style(), before);

        // A slot that was never a cpu starts from balanced / normal, and
        // another slot is not affected.
        assert!(!ModalChoice::Difficulty(0, 2).apply(&mut settings), "human");
        assert_eq!(settings.players[3].cpu_memory.difficulty, 5);
    }

    #[test]
    fn team_header_is_clickable() {
        let setup = SetupScreen::new();
        assert_eq!(
            setup.hit_test(&Settings::default(), &test_sizes(), 90.0, 82.0),
            Some(SetupHit::AllTeams)
        );
    }

    #[test]
    fn keyboard_list_marks_merged_input_players() {
        let mut settings = Settings::default();
        let available = [10u32, 20u32];
        // P1/P2 are active but unassigned: they use merged input.
        let (assigned, merged) = keyboard_users(&settings, 10, &available, false);
        assert!(assigned.is_empty());
        assert_eq!(merged, vec!["P1*".to_string(), "P2*".to_string()]);

        settings.players[0].set_keyboard_id(10);
        settings.players[1].set_keyboard_id(20);
        let (assigned, merged) = keyboard_users(&settings, 10, &available, false);
        assert_eq!(assigned, vec!["P1".to_string()]);
        assert!(merged.is_empty());

        // An unplugged binding falls back to merged input.
        settings.players[0].set_keyboard_id(30);
        let (assigned, merged) = keyboard_users(&settings, 10, &available, false);
        assert!(assigned.is_empty());
        assert_eq!(merged[0], "P1*");
    }
}

fn hit_is_local_option(hit: SetupHit) -> bool {
    matches!(
        hit,
        SetupHit::Background
            | SetupHit::Sounds
            | SetupHit::Speech
            | SetupHit::Music
            | SetupHit::Volume
            | SetupHit::Stereo
    )
}
