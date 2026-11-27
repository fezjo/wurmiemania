//! Match simulation and the high-level state machine.
//!
//! This is the Rust equivalent of the original `DAT_00905354` state machine and
//! the per-round world. It deliberately keeps rendering and menu layout out of
//! the simulation.

pub mod ai;
pub mod bonus;
pub mod entities;
pub mod grid;
pub mod jobs;
pub mod rng;
pub mod settings;
pub mod worm;

use crate::sim::bonus::{BonusEvent, BonusSystem};
use crate::sim::entities::{Entities, EntityContext};
use crate::sim::grid::{Grid, WORM_COLORS};
use crate::sim::jobs::JobEvent;
use crate::sim::rng::DelphiRng;
use crate::sim::settings::{PlayerKind, Settings};
use crate::sim::worm::Worm;

pub const MAX_PLAYERS: usize = 12;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum MatchMode {
    Deathmatch,
    TeamDeathmatch,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Phase {
    MainMenu,
    Setup,
    About,
    /// Countdown 3, 2, 1, GO. `index` 0..3, timer counts down.
    Countdown { index: u8 },
    Playing,
    /// Intermediate result, waiting for human fire keys.
    RoundOver,
    /// Final result screen.
    MatchOver,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum CountdownLabel {
    Three,
    Two,
    One,
    Go,
}

impl Phase {
    pub fn countdown_label(self) -> Option<CountdownLabel> {
        match self {
            Phase::Countdown { index: 0 } => Some(CountdownLabel::Three),
            Phase::Countdown { index: 1 } => Some(CountdownLabel::Two),
            Phase::Countdown { index: 2 } => Some(CountdownLabel::One),
            Phase::Countdown { index: 3 } => Some(CountdownLabel::Go),
            _ => None,
        }
    }

    pub fn is_countdown(self) -> bool {
        matches!(self, Phase::Countdown { .. })
    }
}

#[derive(Debug, Clone)]
pub struct InputSnapshot {
    /// Windows virtual-key state, indexed by VK code.
    pub keys: [bool; 256],
    /// Set for one frame when a key transitions from up to down.
    pub pressed: [bool; 256],
    pub mouse_x: f32,
    pub mouse_y: f32,
    pub mouse_clicked: bool,
}

impl Default for InputSnapshot {
    fn default() -> Self {
        Self {
            keys: [false; 256],
            pressed: [false; 256],
            mouse_x: 0.0,
            mouse_y: 0.0,
            mouse_clicked: false,
        }
    }
}

impl InputSnapshot {
    pub fn key(&self, vk: u8) -> bool {
        self.keys[vk as usize]
    }

    pub fn key_pressed(&self, vk: u8) -> bool {
        self.pressed[vk as usize]
    }
}

#[derive(Debug, Clone)]
pub struct RoundResult {
    pub winner: Option<usize>,
    pub winner_team: Option<u8>,
    pub draw: bool,
}

pub struct Game {
    pub settings: Settings,
    pub grid: Grid,
    pub worms: [Worm; MAX_PLAYERS],
    pub entities: Entities,
    pub bonus: BonusSystem,
    pub pending_sounds: Vec<&'static str>,
    pub rng: DelphiRng,
    pub phase: Phase,
    pub mode: MatchMode,
    pub scores: [u32; MAX_PLAYERS],
    pub team_scores: [u32; 4],
    pub remaining_games: u32,
    pub game_number: u32,
    pub game_time: f64,
    pub phase_timer: f64,
    pub speed: f64,
    pub round_start_time: f64,
    pub last_result: Option<RoundResult>,
    pub ready: [bool; MAX_PLAYERS],
    /// Visual death markers: (player, x, y, age seconds).
    pub deaths: Vec<(usize, f64, f64, f64)>,
    pub deaths_total: u64,
    /// Teleport visual effects: (x, y, age).
    pub teleport_fx: Vec<(f64, f64, f64)>,
    pub logs: Vec<String>,
    /// 0..1 for the original “Positions: Surprise” countdown.
    pub worms_visible: bool,
    pub ai_enabled: bool,
}

impl Game {
    pub fn new(settings: Settings) -> Self {
        let mut worms: [Worm; MAX_PLAYERS] = std::array::from_fn(|i| {
            Worm::from_setup(i, &settings.players[i], WORM_COLORS[i])
        });
        // Keep the colour table authoritative even if a setup record changes.
        for (i, worm) in worms.iter_mut().enumerate() {
            worm.color_t = WORM_COLORS[i];
            worm.color = grid::tcolor_rgb(WORM_COLORS[i]);
        }
        Self {
            settings,
            grid: Grid::new(),
            worms,
            entities: Entities::new(),
            bonus: BonusSystem::new(),
            pending_sounds: Vec::new(),
            rng: DelphiRng::from_time(),
            phase: Phase::MainMenu,
            mode: MatchMode::Deathmatch,
            scores: [0; MAX_PLAYERS],
            team_scores: [0; 4],
            remaining_games: settings.game_count(),
            game_number: 0,
            game_time: 0.0,
            phase_timer: 0.0,
            speed: settings.constant_speed() as f64,
            round_start_time: 0.0,
            last_result: None,
            ready: [false; MAX_PLAYERS],
            deaths: Vec::new(),
            deaths_total: 0,
            teleport_fx: Vec::new(),
            logs: Vec::new(),
            worms_visible: true,
            ai_enabled: true,
        }
    }

    pub fn set_settings(&mut self, settings: Settings) {
        self.settings = settings;
        for (i, worm) in self.worms.iter_mut().enumerate() {
            let color = worm.color;
            let color_t = worm.color_t;
            *worm = Worm::from_setup(i, &self.settings.players[i], WORM_COLORS[i]);
            worm.color = color;
            worm.color_t = color_t;
        }
        self.remaining_games = self.settings.game_count();
    }

    pub fn active_indices(&self) -> Vec<usize> {
        self.settings
            .players
            .iter()
            .enumerate()
            .filter(|(_, p)| p.kind.is_active())
            .map(|(i, _)| i)
            .collect()
    }

    pub fn alive_indices(&self) -> Vec<usize> {
        self.worms
            .iter()
            .filter(|w| w.active && w.alive)
            .map(|w| w.index)
            .collect()
    }

    pub fn alive_team_count(&self) -> usize {
        let mut teams = [false; 5];
        for w in &self.worms {
            if w.active && w.alive && (1..=4).contains(&w.team) {
                teams[w.team as usize] = true;
            }
        }
        teams.iter().filter(|&&v| v).count()
    }

    pub fn start_match(&mut self, mode: MatchMode) {
        self.mode = mode;
        self.scores = [0; MAX_PLAYERS];
        self.team_scores = [0; 4];
        self.remaining_games = self.settings.game_count();
        self.game_number = 0;
        self.last_result = None;
        self.start_round();
    }

    pub fn start_round(&mut self) {
        self.game_number += 1;
        self.game_time = 0.0;
        self.grid.clear();
        self.last_result = None;
        self.ready = [false; MAX_PLAYERS];
        self.deaths.clear();
        self.teleport_fx.clear();
        self.entities.reset();
        self.bonus.reset();
        self.bonus
            .set_team_mode(matches!(self.mode, MatchMode::TeamDeathmatch));
        self.pending_sounds.clear();

        // Resolve random jobs and reset all worms.
        for i in 0..MAX_PLAYERS {
            let mut setup = self.settings.players[i];
            if setup.job == 0xff {
                setup.job = (self.rng.range(20) + 1) as u8;
                self.settings.players[i].job = setup.job;
            }
            let color = WORM_COLORS[i];
            self.worms[i] = Worm::from_setup(i, &setup, color);
        }

        let active = self.active_indices();
        self.place_worms(&active);

        self.speed = if self.settings.constant_speed {
            self.settings.constant_speed() as f64
        } else {
            self.settings.from_speed() as f64
        };
        for w in &mut self.worms {
            if w.active {
                w.speed = self.speed;
            }
        }
        self.phase = Phase::Countdown { index: 0 };
        self.phase_timer = 0.6;
        self.worms_visible = self.settings.show_positions;
    }

    fn place_worms(&mut self, active: &[usize]) {
        let n = active.len().max(1);
        // Assign order slots and shuffle them with the original 101 swaps.
        let mut order: Vec<usize> = active.to_vec();
        for _ in 0..101 {
            if order.len() < 2 {
                break;
            }
            let a = self.rng.range(order.len() as u32) as usize;
            let b = self.rng.range(order.len() as u32) as usize;
            order.swap(a, b);
        }

        let mode = self.settings.start_position;
        let mut used: Vec<(f64, f64)> = Vec::new();
        for (slot, &index) in order.iter().enumerate() {
            let (x, y, mut heading) = match mode {
                0 => {
                    let a = 360.0 * slot as f64 / n as f64;
                    (304.0 + 273.6 * a.to_radians().cos(), 204.0 + 183.6 * a.to_radians().sin(), 0.0)
                }
                1 => {
                    let a = 360.0 * slot as f64 / n as f64;
                    (304.0 + 60.8 * a.to_radians().cos(), 204.0 + 40.8 * a.to_radians().sin(), 0.0)
                }
                2 => {
                    let a = 360.0 * slot as f64 / n as f64;
                    (304.0 + 243.2 * a.to_radians().cos(), 204.0 + 163.2 * a.to_radians().sin(), 0.0)
                }
                3 => {
                    // Proportional spacing. The original n=2/n=3 special
                    // cases place worms at the centre/right edge; clamping to
                    // the playable area is required because x=608 is outside
                    // the 0..607 grid.
                    if n == 3 {
                        (((slot + 1) as f64) * 608.0 / 4.0, 204.0, 0.0)
                    } else if n == 2 {
                        (((slot + 1) as f64) * 608.0 / 3.0, 204.0, 0.0)
                    } else {
                        let cols = (n as f64).sqrt().round().max(1.0) as usize;
                        let cols = if n != cols * cols { cols + 1 } else { cols };
                        let rows = (n as f64).sqrt().round().max(1.0) as usize;
                        (
                            (((slot % cols) + 1) as f64) * 608.0 / (cols + 1) as f64,
                            (((slot / cols) + 1) as f64) * 408.0 / (rows + 1) as f64,
                            0.0,
                        )
                    }
                }
                5 => (
                    16.0,
                    (slot as f64 + 0.5) * 408.0 / n as f64,
                    0.0,
                ),
                _ => {
                    // Mode 4: random with 100 px clearance from earlier worms.
                    let mut x = 50.0;
                    let mut y = 50.0;
                    for _ in 0..200 {
                        x = 50.0 + self.rng.range(508) as f64;
                        y = 50.0 + self.rng.range(308) as f64;
                        if used
                            .iter()
                            .all(|&(ux, uy)| ((x - ux).powi(2) + (y - uy).powi(2)).sqrt() >= 100.0)
                        {
                            break;
                        }
                    }
                    (x, y, 0.0)
                }
            };
            if mode <= 2 {
                heading = (y - 204.0).atan2(x - 288.0).to_degrees();
                if mode == 1 {
                    heading += 180.0;
                } else if mode == 2 {
                    heading += 90.0;
                }
            }
            if mode == 3 || mode == 4 {
                heading = self.rng.range(360) as f64;
            }
            if mode == 5 {
                heading = 0.0;
            }
            used.push((x, y));

            let worm = &mut self.worms[index];
            worm.spawn(&mut self.grid, x, y, heading);
            worm.team = self.settings.players[index].team;
        }
    }

    /// Advance the state machine and, while playing, the simulation.
    pub fn update(&mut self, dt: f64, input: &InputSnapshot) {
        self.phase_timer -= dt;

        match self.phase {
            Phase::Countdown { index } => {
                if self.phase_timer <= 0.0 {
                    if index >= 3 {
                        self.phase = Phase::Playing;
                        self.round_start_time = 0.0;
                        self.worms_visible = true;
                    } else {
                        self.phase = Phase::Countdown { index: index + 1 };
                        self.phase_timer = 0.6;
                    }
                }
            }
            Phase::Playing => self.tick_playing(dt, input),
            Phase::RoundOver => {
                // Each human latches ready independently when their own fire
                // key is pressed. CPU players are ready immediately.
                for i in self.active_indices() {
                    let player = self.settings.players[i];
                    if player.kind == PlayerKind::Human && input.key_pressed(player.key_fire) {
                        self.ready[i] = true;
                    }
                }
                let all_ready = self.active_indices().iter().all(|&i| {
                    self.settings.players[i].kind != PlayerKind::Human || self.ready[i]
                });
                if all_ready {
                    if self.remaining_games == 0 {
                        self.phase = Phase::MatchOver;
                    } else {
                        self.start_round();
                    }
                }
            }
            Phase::MatchOver => {}
            _ => {}
        }
    }

    fn tick_playing(&mut self, dt: f64, input: &InputSnapshot) {
        // The original clamps a long frame delta to 0.01 s before physics.
        let dt = if dt > 0.1 { 0.01 } else { dt };
        self.game_time += dt;

        // Speed interpolation per the original 10-second accelerating ramp.
        if !self.settings.constant_speed {
            let from = self.settings.from_speed() as f64;
            let to = self.settings.to_speed() as f64;
            let t = (self.game_time / 10.0).min(1.0);
            self.speed = from + (to - from) * t;
        }

        for death in &mut self.deaths {
            death.3 += dt;
        }
        self.deaths.retain(|death| death.3 < 1.0);
        for fx in &mut self.teleport_fx {
            fx.2 += dt;
        }
        self.teleport_fx.retain(|fx| fx.2 < 0.5);
        let mut new_deaths: Vec<(usize, f64, f64)> = Vec::new();
        let others_snapshot = self.worms.clone();
        let bonus_boxes: Vec<ai::BonusBox> = self
            .bonus
            .slots
            .iter()
            .filter(|slot| slot.phase.is_pickable())
            .map(|slot| ai::BonusBox {
                x: slot.x,
                y: slot.y,
                kind: slot.kind.code(),
                state: slot.phase.code(),
            })
            .collect();

        for i in 0..MAX_PLAYERS {
            if !self.worms[i].active || !self.worms[i].alive {
                continue;
            }
            let setup = self.settings.players[i];
            let w = &mut self.worms[i];
            if setup.kind == PlayerKind::Human {
                w.left = input.key(setup.key_left);
                w.right = input.key(setup.key_right);
                w.fire = input.key(setup.key_fire);
            } else if self.ai_enabled {
                ai::update_cpu_with(
                    w,
                    &self.grid,
                    &others_snapshot,
                    &self.settings,
                    &bonus_boxes,
                    matches!(self.mode, MatchMode::TeamDeathmatch),
                    self.game_time,
                    dt,
                    &mut self.rng,
                );
            } else {
                w.left = false;
                w.right = false;
                w.fire = false;
            }
            w.speed = self.speed;
            if w.update(&mut self.grid, dt) {
                new_deaths.push((i, w.x, w.y));
            }
        }
        for (index, x, y) in new_deaths {
            if let Some(worm) = self.worms.get(index) {
                self.entities.spawn_rip(index, x, y, worm.heading);
            }
            self.deaths.push((index, x, y, 0.0));
            self.deaths_total += 1;
            self.pending_sounds.push("death.mp3");
        }

        self.update_effects(dt);
        let job_events = jobs::update(self, dt);
        self.handle_job_events(job_events);

        // Remove stopped-pause flags after the owning worm releases fire.
        let alive = self.alive_indices();
        let needed = match self.mode {
            MatchMode::Deathmatch => 2,
            MatchMode::TeamDeathmatch => 2,
        };
        let remaining = match self.mode {
            MatchMode::Deathmatch => alive.len(),
            MatchMode::TeamDeathmatch => self.alive_team_count(),
        };
        if remaining < needed {
            self.finish_round();
        }
    }

    fn update_effects(&mut self, dt: f64) {
        self.bonus.set_speed(self.speed);
        let events = self.bonus.update(
            &mut self.worms,
            &mut self.grid,
            &self.settings,
            &mut self.rng,
            self.game_time,
            dt,
        );
        for event in events {
            match event {
                BonusEvent::Spawn { sound, .. } | BonusEvent::Pickup { sound, .. } => {
                    self.pending_sounds.push(sound);
                }
                BonusEvent::Fireball {
                    owner,
                    x,
                    y,
                    dx,
                    dy,
                } => {
                    self.entities
                        .spawn_bonus_fireball(owner, x, y, dx, dy);
                }
                BonusEvent::Bomb { x, y, .. } => {
                    self.entities.spawn_bomb(x, y);
                }
                BonusEvent::Digger { owner, x, y } => {
                    self.entities.spawn_digger_at(owner, x, y);
                }
                BonusEvent::Xonix { x, y } => {
                    self.entities.spawn_xonix_at(x, y);
                }
            }
        }

        let mut ctx = EntityContext {
            grid: &mut self.grid,
            worms: &mut self.worms,
            rng: &mut self.rng,
            now: self.game_time,
        };
        self.entities.update(&mut ctx, dt);
        for sound in self.entities.take_sounds() {
            self.pending_sounds.push(sound.name);
        }
    }

    fn handle_job_events(&mut self, events: Vec<JobEvent>) {
        for event in events {
            match event {
                // jobs.rs already spawns projectiles/entities through
                // `game.entities`; consume the remaining presentation events
                // here. Only job-inflicted kills need a death marker/sound.
                JobEvent::Teleported { to, .. } => {
                    self.teleport_fx.push((to.0, to.1, 0.0));
                    self.pending_sounds.push("teleport.mp3");
                }
                JobEvent::WormKilled { victim, .. } => {
                    if let Some(worm) = self.worms.get(victim) {
                        let (x, y, heading) = (worm.x, worm.y, worm.heading);
                        self.entities.spawn_rip(victim, x, y, heading);
                        self.deaths.push((victim, x, y, 0.0));
                        self.deaths_total += 1;
                        self.pending_sounds.push("death.mp3");
                    }
                }
                _ => {}
            }
        }
    }

    fn finish_round(&mut self) {
        let alive = self.alive_indices();
        let result = match self.mode {
            MatchMode::Deathmatch => {
                let winner = if alive.len() == 1 { Some(alive[0]) } else { None };
                if let Some(w) = winner {
                    self.scores[w] += 1;
                }
                RoundResult {
                    winner,
                    winner_team: None,
                    draw: winner.is_none(),
                }
            }
            MatchMode::TeamDeathmatch => {
                let mut teams: Vec<u8> = self
                    .worms
                    .iter()
                    .filter(|w| w.active && w.alive && (1..=4).contains(&w.team))
                    .map(|w| w.team)
                    .collect();
                teams.sort_unstable();
                teams.dedup();
                let winner_team = if teams.len() == 1 { Some(teams[0]) } else { None };
                if let Some(t) = winner_team {
                    if (1..=4).contains(&t) {
                        self.team_scores[(t - 1) as usize] += 1;
                    }
                }
                RoundResult {
                    winner: None,
                    winner_team,
                    draw: winner_team.is_none(),
                }
            }
        };

        self.last_result = Some(result);
        // CPU players are ready immediately; humans must press fire.
        for i in self.active_indices() {
            self.ready[i] = self.settings.players[i].kind.is_cpu();
        }
        self.remaining_games = self.remaining_games.saturating_sub(1);
        self.phase = if self.remaining_games == 0 {
            Phase::MatchOver
        } else {
            Phase::RoundOver
        };
        self.phase_timer = 0.0;
    }

    pub fn winner_score(&self, index: usize) -> u32 {
        self.scores.get(index).copied().unwrap_or(0)
    }

    pub fn team_score(&self, team: u8) -> u32 {
        if (1..=4).contains(&team) {
            self.team_scores[(team - 1) as usize]
        } else {
            0
        }
    }

    pub fn message(&mut self, text: impl Into<String>) {
        self.logs.push(text.into());
        if self.logs.len() > 20 {
            self.logs.remove(0);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::sim::settings::Settings;

    #[test]
    fn match_starts_with_two_active_worms() {
        let settings = Settings::default();
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        assert_eq!(game.active_indices(), vec![0, 1]);
        assert!(game.worms[0].alive);
        assert!(game.worms[1].alive);
        assert_eq!(game.remaining_games, 50);
    }

    #[test]
    fn race_mode_keeps_last_player_inside_field() {
        let mut settings = Settings::default();
        for player in settings.players.iter_mut().take(6) {
            player.kind = PlayerKind::CpuIq0;
        }
        settings.start_position = 5;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        for worm in game.worms.iter().take(6) {
            assert!(worm.active && worm.alive);
            assert!(worm.y >= 0.0 && worm.y < 408.0);
        }
        assert!(game.worms[5].y < 400.0);
    }

    #[test]
    fn team_match_awards_team_round_win() {
        let mut settings = Settings::default();
        settings.players[1].team = 2;
        let mut game = Game::new(settings);
        game.start_match(MatchMode::TeamDeathmatch);
        assert_eq!(game.alive_team_count(), 2);
        game.worms[0].die();
        game.finish_round();
        assert_eq!(game.team_scores[1], 1);
        assert!(matches!(game.phase, Phase::RoundOver));
    }

    #[test]
    fn final_round_enters_match_over() {
        let settings = Settings::default();
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        game.remaining_games = 1;
        game.worms[0].die();
        game.finish_round();
        assert_eq!(game.phase, Phase::MatchOver);
    }

    #[test]
    fn countdown_reaches_playing() {
        let settings = Settings::default();
        let mut game = Game::new(settings);
        game.start_match(MatchMode::Deathmatch);
        let input = InputSnapshot::default();
        for _ in 0..160 {
            game.update(1.0 / 60.0, &input);
        }
        assert_eq!(game.phase, Phase::Playing);
    }
}
