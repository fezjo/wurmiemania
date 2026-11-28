# UI shell and menu

Source: `analysis/decomp/decomp2/0089468c_FUN_0089468c.c`,
`00894904_FUN_00894904.c`, `0089496c_FUN_0089496c.c`,
`008949d8_FUN_008949d8.c`, `00894a58_FUN_00894a58.c`,
`00894bb8_FUN_00894bb8.c`, `00894bf4_FUN_00894bf4.c`,
`00894c2c_FUN_00894c2c.c`, `00894c88_FUN_00894c88.c`,
`00894cb8_FUN_00894cb8.c`, `0089f130_FUN_0089f130.c`,
`0089f05c_FUN_0089f05c.c`, `008b992c_FUN_008b992c.c`,
`008b9954_FUN_008b9954.c`, `008a295c_FUN_008a295c.c`,
`008a60e0_FUN_008a60e0.c`, `008c1628_FUN_008c1628.c`,
`008c15e4_FUN_008c15e4.c`, `008c1384_FUN_008c1384.c`,
`008c12c4_FUN_008c12c4.c`, `00895d90_FUN_00895d90.c`,
`00896c10_FUN_00896c10.c`. Constants via `analysis/tools/pe.py`;
disassembly checked with `objdump` against `../wurmiemania/WurmieMania.exe`.

## Overview

All menu UI is a single linked list of `TMenuItem`-like records owned by one
manager object (`DAT_009054b0`). Each record owns one `TGLHUDSprite`. There is no
retained widget tree, no font, and no keyboard navigation: every label is a
pre-rendered material from `menu_items.dat` / the scene material libraries,
placed at an integer screen position, and every frame `FUN_0089f130`
re-computes which record the mouse is over and resizes sprites directly.

The same manager is reused for the main menu, the setup screen, setup modal
pickers, the About overlay, the round/match result screens and the countdown
labels. The active "layer" is a field of the manager, not of the screen; see
§Layer rules.

### The hover behaviour, in one paragraph

Every frame, for every record with `hoverable (+0x30) != 0`, `FUN_0089f130`
performs a strict rectangle test against the **base** hit size (`+0x18/+0x1c`
times the record's base scale), not against the currently animated sprite
size. Every record that passes is grown **multiplicatively** by `1 + 0.3*dt`
per frame and clamped to `1.05 * textureWidth * baseScale` only after it
exceeds that cap. Every record with `+0x30 != 0` that fails is shrunk by
`1 - 0.3*dt` per frame until it reaches `textureWidth * baseScale`.
`DAT_009054b4` is set to the id of the **last** passing record in list order
(0 if none). There is no sine wave, no per-hover timer, no easing curve, and no
reset-to-rest on mouse-out; the sprite's `Position` is never changed, so growth
is symmetric about the centre that `FUN_0089468c` stored at construction.

## Data layout

### Menu manager `DAT_009054b0`

Created by `FUN_00894904` (`0x894904`):

```c
// 00894904_FUN_00894904.c:18
  param_1[1] = 0;   // +0x04 head
  param_1[2] = 0;   // +0x08 tail
  param_1[3] = 0;   // +0x0c unused/zero
  param_1[4] = 1;   // +0x10 layer = 1
```

| Offset | Type | Meaning | Evidence |
|---:|---|---|---|
| `+0x04` | pointer | head of singly linked list | `008949d8_FUN_008949d8.c:22-28` |
| `+0x08` | pointer | tail | `008949d8_FUN_008949d8.c:28` |
| `+0x0c` | int | initialised 0, not used by the menu code | `00894904_FUN_00894904.c:20` |
| `+0x10` | int | active layer: `1` normal, `2` modal | `0089f130_FUN_0089f130.c:37-38`; `008a60e0_FUN_008a60e0.c:2166` |
| `+0x14` | int | saved hover id of the item that opened a modal | `008a60e0_FUN_008a60e0.c:2167`; `008a4914_FUN_008a4914.c:34` |

### Menu item

All fields are written by `FUN_0089468c` (`0x89468c`).

| Offset | Type | Meaning | Evidence |
|---:|---|---|---|
| `+0x00` | VMT | Delphi object | `0089468c_FUN_0089468c.c:31` (`FUN_00803ee8`) |
| `+0x04` | pointer | next node | `0089468c_FUN_0089468c.c:39` |
| `+0x08` | int | anchor X (screen/world pixels, integer) | `0089468c_FUN_0089468c.c:40`; setter at `79-81` |
| `+0x0c` | int | anchor Y | `0089468c_FUN_0089468c.c:41`; setter at `82-84` |
| `+0x10` | int | material texture width | `0089468c_FUN_0089468c.c:69-70` |
| `+0x14` | int | material texture height | `0089468c_FUN_0089468c.c:73-74` |
| `+0x18` | int | hit-test width from `menu_items.dat` table | `0089468c_FUN_0089468c.c:66`; `008945d0_FUN_008945d0.c:39` |
| `+0x1c` | int | hit-test height from `menu_items.dat` table | `0089468c_FUN_0089468c.c:66`; `008945d0_FUN_008945d0.c:40` |
| `+0x20` | int | id | `0089468c_FUN_0089468c.c:42` |
| `+0x28` | double | base scale (8 bytes, `+0x28/+0x2c`) | `0089468c_FUN_0089468c.c:44-45` |
| `+0x30` | byte | clickable / hoverable flag | `0089468c_FUN_0089468c.c:43`; used `0089f130_FUN_0089f130.c:27` |
| `+0x34` | int | item layer: `2` = belongs to a modal | `0089468c_FUN_0089468c.c:46`; rule `0089f130_FUN_0089f130.c:37-38` |
| `+0x38` | pointer | owned `TGLHUDSprite` | `0089468c_FUN_0089468c.c:48-50` |

`+0x10/+0x14` and `+0x18/+0x1c` are **different** numbers and are used for
different things:

* `+0x10/+0x14` are read from the material's texture object. They are the size
  the sprite is drawn at (times scale) and the basis of the hover cap.
* `+0x18/+0x1c` are looked up by material name in the table at
  `PTR_DAT_008c3f48`; unknown names default to `16×16`
  (`008945d0_FUN_008945d0.c:38-45`). They are used **only** for the mouse hit
  box, multiplied by the base scale.

`FUN_00888cbc` and `FUN_00888ce4` are plain setters for the sprite's float
`Width` (offset `+0x98`) and `Height` (`+0x9c`); they never touch position:

```c
// 00888cbc_FUN_00888cbc.c:5-11  (Width)
  if ((float)param_1[0x26] != param_4) {
    param_1[0x26] = (int)param_4;
    (**(code **)(*param_1 + 0x34))();
  }
// 00888ce4_FUN_00888ce4.c:5-11  (Height, field 0x27 = byte 0x9c)
```

### Global cursor / hover / click state

| Address | Type | Meaning | Evidence |
|---|---|---|---|
| `0x9054b4` | int | hover result id, written every frame by `FUN_0089f130` | `0089f130_FUN_0089f130.c:25,40` |
| `0x9054b8` | int | previous frame's hover id, only used for warning speech | `008a60e0_FUN_008a60e0.c:2063,2068,2073` |
| `0x9054bc` | int | cursor coordinate consumed as **X** by the hit test | `0089f130_FUN_0089f130.c:29,30`; written `008b992c` |
| `0x9054c0` | int | cursor coordinate consumed as **Y** by the hit test | `0089f130_FUN_0089f130.c:33,34`; written `008b992c` |
| `0x9054c4` | byte | click latch, set to 1 on `OnClick` | `008b9954_FUN_008b9954.c:6` |
| `0x8c8a44` | double | frame `dt` in seconds, written by the frame hook | `00896c10_FUN_00896c10.c:27` |

`0x9054bc/c0` is the only mouse-position source. There is no conversion from
client pixels to the 640×480 world; the integers are used directly. The viewer
in the form is 617×433 client pixels (`analysis/TFORM1.dfm.txt:16-22`), so if
the original viewer is not exactly 640×480 the hit boxes and the drawn world
can be offset relative to each other.

## Exact algorithm

### 1. Menu item constructor `FUN_0089468c` (`0x89468c`)

Signature in source order (last two arguments are **Y then X**):

```
FUN_0089468c(Self, classCreateFlag, next,
             itemLayer, scaleLowDword, scaleHighDword,
             hoverableByte, materialName, id, y, x)
```

The double scale is passed as two 32-bit stack words because Delphi passes
8-byte floats on the stack; `param_5` is the low word and `param_6` the high
word. Call sites show the pairs `0x9999999a,0x3ff19999` = `1.1`,
`0x33333333,0x3ff33333` = `1.2`, `0,0x3ff00000` = `1.0`.

```c
// 0089468c_FUN_0089468c.c:39-46
  *(undefined4 *)(param_1 + 4) = param_3;      // next
  *(undefined4 *)(param_1 + 8) = param_11;     // x
  *(undefined4 *)(param_1 + 0xc) = param_10;   // y
  *(undefined4 *)(param_1 + 0x20) = param_9;   // id
  *(undefined1 *)(param_1 + 0x30) = param_7;   // hoverable
  *(undefined4 *)(param_1 + 0x28) = param_5;   // scale low
  *(undefined4 *)(param_1 + 0x2c) = param_6;   // scale high
  *(undefined4 *)(param_1 + 0x34) = param_4;   // item layer
```

Sprite creation and material:

```c
// 0089468c_FUN_0089468c.c:48-53
  uVar1 = FUN_00803d80(*(int **)(*(int *)PTR_DAT_008c4040 + 0x310),
                       PTR_PTR_0088e490,...);
  *(undefined4 *)(param_1 + 0x38) = uVar1;              // sprite
  FUN_008777fc(*(int *)(*(int *)(param_1 + 0x38) + 0x90), // material library
               *(undefined4 *)(*(int *)PTR_DAT_008c4040 + 0x32c)); // GLMLmenu
  FUN_0087783c(*(int *)(*(int *)(param_1 + 0x38) + 0x90), param_8); // name
```

The loop at `54-65` scans the scene material library for the material whose
name compares equal to `param_8`; the index it stops on is then used at `67-74`
to read the material texture's width and height into `+0x10/+0x14` through two
virtual calls (`+0x18` and `+0x14`). The Ghidra text loses the compare result;
the disassembly at `0x894763-0x89478f` shows `FUN_00804d40` (AnsiCompare) and
`jne` back to the loop head.

Hit-test metrics from `menu_items.dat`:

```c
// 0089468c_FUN_0089468c.c:66
  FUN_008945d0((undefined4 *)(param_1 + 0x1c),
               (undefined4 *)(param_1 + 0x18), param_8);
```

Sprite size and position:

```c
// 0089468c_FUN_0089468c.c:75-85
  FUN_00888ce4(sprite, (float)iVar2                   // +0x14 (height)
                       * (float)(double)CONCAT44(param_6,param_5));
  FUN_00888cbc(sprite, (float)*(int *)(param_1 + 0x10) // +0x10 (width)
                       * (float)(double)CONCAT44(param_6,param_5));
  FUN_0086cdb8(sprite->Position, 0,
               (int)(sprite->Width  / _DAT_008948b8 + (float)*(int *)(param_1 + 8)));
  FUN_0086cdb8(sprite->Position, 1,
               (int)(sprite->Height / _DAT_008948b8 + (float)*(int *)(param_1 + 0xc)));
  (**(code **)(*sprite + 0x3c))(sprite, 1);            // Visible := true
```

`_DAT_008948b8` is a **32-bit float 2.0** (`0x40000000`), not an 80-bit
constant. Therefore:

```
sprite.Position.X = trunc(x + textureWidth  * scale / 2)
sprite.Position.Y = trunc(y + textureHeight * scale / 2)
```

The class passed to the constructor (`PTR_PTR_0088e490`) resolves to
**`TGLHUDSprite`** (VMT at `0x88e4dc`, class-name pointer `VMT-0x2c` →
`0x88e54c` = `TGLHUDSprite`). `TGLHUDSprite.DoRender` builds its quad from
`-Width/2..+Width/2` around `Position` and translates with
`(Position.X, viewPortHeight/2 - Position.Y)`, i.e. 2D screen pixels with the
origin at the top-left and `+Y` downward. The constructor is therefore
converting the item's top-left layout anchor `(x,y)` into the sprite's
**centre**. `FUN_00888cbc/ce4` only change width/height, so every later hover
resize is symmetric about that same constructed centre; position is never
recomputed.

The `(int)` casts Ghidra prints in front of these calls are decompiler noise:
the disassembly (`0x894839`, `0x89485e`) stores the sum with `fstp dword`, so
`Position` is the exact float `x + width/2`, `y + height/2`; nothing is
truncated.

Finally `Visible := true` is unconditional at line `85`; the `+0x30` byte is
**not** the sprite visibility, only the hover/click flag.

### 2. Append `FUN_008949d8` (`0x8949d8`)

```c
// 008949d8_FUN_008949d8.c:20-28
  uVar1 = FUN_0089468c((int)PTR_DAT_00894520,'\x01',0,
                       param_4,param_5,param_6,param_7,param_8,
                       param_9,param_3,param_2);
  if (*(int *)(param_1 + 4) == 0) {
    *(undefined4 *)(param_1 + 4) = uVar1;      // head
  } else {
    *(undefined4 *)(*(int *)(param_1 + 8) + 4) = uVar1; // tail->next
  }
  *(undefined4 *)(param_1 + 8) = uVar1;        // tail
```

Source order: `(manager, x, y, itemLayer, scaleLow, scaleHigh, hoverable,
materialName, id)`. Appends at the tail, no duplicate check, no sort.

### 3. Append with explicit size `FUN_00894a58` (`0x894a58`)

Same as above, but after construction the texture-derived size is overwritten
with the caller's explicit width/height, and the sprite is re-centred from the
same `(x,y)`:

```c
// 00894a58_FUN_00894a58.c:30-35
  FUN_00888cbc(sprite, (float)param_11);   // width
  FUN_00888ce4(sprite, (float)param_10);   // height
  FUN_0086cdb8(position, 0,
               (int)(sprite->Width  / _DAT_00894b84 + (float)param_2));
  FUN_0086cdb8(position, 1,
               (int)(sprite->Height / _DAT_00894b84 + (float)param_3));
```

`_DAT_00894b84` is the same float 2.0. Source order:
`(manager, x, y, itemLayer, scaleLow, scaleHigh, hoverable, materialName, id,
height, width)` — height before width.

It also records the last explicit geometry in globals, which other UI code uses
to place a following box relative to the previous one:

```c
// 00894a58_FUN_00894a58.c:43-47
  *(int *)PTR_DAT_008c4078 = param_2;   // last x
  *(int *)PTR_DAT_008c3fcc = param_3;   // last y
  *(int *)PTR_DAT_008c3f60 = param_11;  // last width
  *(int *)PTR_DAT_008c3f54 = param_10;  // last height
  *PTR_DAT_008c4028 = 1;                // "has geometry" flag
```

### 4. Clear `FUN_0089496c` (`0x89496c`)

```c
// 0089496c_FUN_0089496c.c:9-14
  while (piVar2 = *(int **)(param_1 + 4), piVar2 != (int *)0x0) {
    iVar1 = piVar2[1];
    FUN_00803b84(piVar2);
    *(int *)(param_1 + 4) = iVar1;
  }
  *(undefined4 *)(param_1 + 8) = 0;
```

Frees every item object with `TObject.Free` (`FUN_00803b84`), resets head and
tail. It does **not** reset the manager layer `+0x10` or the saved id `+0x14`.
Whether the item destructor also frees the owned sprite was not checked here.

### 5. Remove by id `FUN_00894bf4` (`0x894bf4`)

```c
// 00894bf4_FUN_00894bf4.c:14-18
      if (param_2 == *(int *)(iVar2 + 0x20)) {
        FUN_00894bb8(param_1,iVar3);
        bVar1 = true;
```

First match only, by id, then `FUN_00894bb8` unlinks/frees it and fixes the
tail pointer (`00894bb8_FUN_00894bb8.c:22-29`). No sprite reload or reposition.

### 6. Show / hide one id `FUN_00894c88` / `FUN_00894cb8`

```c
// 00894c88_FUN_00894c88.c:19-20   (show)
      if (param_2 == *(int *)(iVar2 + 0x20)) {
        (**(code **)(**(int **)(iVar2 + 0x38) + 0x3c))(*(int **)(iVar2 + 0x38),1);
// 00894cb8_FUN_00894cb8.c:19-20   (hide)
      if (param_2 == *(int *)(iVar2 + 0x20)) {
        (**(code **)(**(int **)(iVar2 + 0x38) + 0x3c))(*(int **)(iVar2 + 0x38),0);
```

First match by id, calls the sprite's `Visible` setter. These functions do not
touch `+0x30`, `+0x28`, the hit metrics or the position. **Hiding a sprite with
`0x894cb8` does not make it non-hoverable**; only `+0x30` does.

### 7. Rescale `FUN_00894c2c` (`0x894c2c`)

```c
// 00894c2c_FUN_00894c2c.c:19-25
      if (param_2 == *(int *)(iVar3 + 0x20)) {
        FUN_00888ce4(sprite, (float)*(int *)(iVar3 + 0x14)   // texture H
                            * (float)*(double *)(iVar3 + 0x28) // base scale
                            * (float)param_4);
        FUN_00888cbc(sprite, (float)*(int *)(iVar3 + 0x10)   // texture W
                            * (float)*(double *)(iVar3 + 0x28)
                            * (float)param_4);
```

First match by id. Height is set first, then width. It multiplies the **texture**
dimensions, not the hit dimensions, by the base scale and an extra double
factor. It does not change `+0x28`, the hit metrics or `Position`, and the
third argument (`param_3`) is unused by the body.

### 8. Hover and hit test `FUN_0089f130` (`0x89f130`)

Complete algorithm, in original order:

```c
// 0089f130_FUN_0089f130.c:25-41
  DAT_009054b4 = 0;
  for (iVar1 = *(int *)(DAT_009054b0 + 4); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
    if (*(char *)(iVar1 + 0x30) != '\0') {
      local_c = -1;
      if (((((*(int *)(iVar1 + 8) < DAT_009054bc) &&
            ((double)DAT_009054bc <
             (double)*(int *)(iVar1 + 8) +
             (double)*(int *)(iVar1 + 0x18) * *(double *)(iVar1 + 0x28))) &&
           (*(int *)(iVar1 + 0xc) < DAT_009054c0)) &&
          ((double)DAT_009054c0 <
           (double)*(int *)(iVar1 + 0xc) +
           (double)*(int *)(iVar1 + 0x1c) * *(double *)(iVar1 + 0x28))) &&
         ((*(int *)(DAT_009054b0 + 0x10) == 1 ||
          ((*(int *)(DAT_009054b0 + 0x10) == 2 && (*(int *)(iVar1 + 0x34) == 2)))))) {
        local_c = 1;
        DAT_009054b4 = *(undefined4 *)(iVar1 + 0x20);
      }
```

1. Reset the output id to 0.
2. Walk the list from head to tail.
3. Skip any item with `+0x30 == 0`.
4. Hit test, all comparisons strict:
   * `item.x < cursorX < item.x + item.hitW * item.scale`
   * `item.y < cursorY < item.y + item.hitH * item.scale`
   The hit dimensions are `+0x18/+0x1c`; the *current* sprite width/height is
   not used. Consequently the hit box never grows while the sprite animates.
5. Layer rule: manager layer `== 1` accepts every item; manager layer `== 2`
   accepts only items whose `+0x34 == 2`; any other manager layer accepts none.
6. On a hit write the id to `DAT_009054b4`. The loop continues, so the final
   value is the **last hit in list order** (tail-most overlapping item). All
   overlapping items are processed below, not only the last.
7. If hit (`local_c == 1`), grow:

```c
// 0089f130_FUN_0089f130.c:43-48
        FUN_00888cbc(sprite,
                     (float)((_DAT_0089f3cc * (float10)_DAT_008c8a44
                              + (float10)_DAT_0089f3d8)
                             * (float10)*(float *)(sprite + 0x98)));
        FUN_00888ce4(sprite,
                     (float)((_DAT_0089f3cc * (float10)_DAT_008c8a44
                              + (float10)_DAT_0089f3d8)
                             * (float10)*(float *)(sprite + 0x9c)));
```

   i.e. `newW = float((0.3*dt + 1.0) * oldW)` and likewise height. This is
   **multiplicative per frame**, not additive and not time-normalised beyond
   the `dt` factor. At 60 fps the factor is about `1.005` per frame.

8. Cap, only if exceeded:

```c
// 0089f130_FUN_0089f130.c:50-61
        if (_DAT_0089f3dc * (float10)*(int *)(iVar1 + 0x10)
                             * (float10)*(double *)(iVar1 + 0x28)
            < (float10)*(float *)(sprite + 0x98)) {
          FUN_00888cbc(sprite,
                       (float)(_DAT_0089f3dc
                               * (float10)*(int *)(iVar1 + 0x10)
                               * (float10)*(double *)(iVar1 + 0x28)));
          FUN_00888ce4(sprite,
                       (float)(_DAT_0089f3dc
                               * (float10)*(int *)(iVar1 + 0x14)
                               * (float10)*(double *)(iVar1 + 0x28)));
        }
```

   The cap is `1.05 * textureWidth * baseScale` (and height
   `1.05 * textureHeight * baseScale`). Only the width is tested; when it
   exceeds, both dimensions are snapped to the cap. At rest the width is
   exactly `textureWidth * baseScale`, so the maximum visible growth is 5 %.
   Because the grow step is multiplicative and the frame time varies, the
   number of frames to reach the cap depends on `dt` (roughly 10 frames at
   60 fps).

9. If not hit, shrink toward rest:

```c
// 0089f130_FUN_0089f130.c:63-79
      else if ((double)*(int *)(iVar1 + 0x10) * *(double *)(iVar1 + 0x28) <
               (double)*(float *)(sprite + 0x98)) {
        FUN_00888cbc(sprite,
                     (float)(((float10)_DAT_0089f3d8
                              - _DAT_0089f3cc * (float10)_DAT_008c8a44)
                             * (float10)*(float *)(sprite + 0x98)));
        FUN_00888ce4(sprite,
                     (float)(((float10)_DAT_0089f3d8
                              - _DAT_0089f3cc * (float10)_DAT_008c8a44)
                             * (float10)*(float *)(sprite + 0x9c)));
        if ((double)*(float *)(sprite + 0x98) <
            (double)*(int *)(iVar1 + 0x10) * *(double *)(iVar1 + 0x28)) {
          FUN_00888cbc(sprite, (float)*(int *)(iVar1 + 0x10)
                               * (float)*(double *)(iVar1 + 0x28));
          FUN_00888ce4(sprite, (float)*(int *)(iVar1 + 0x14)
                               * (float)*(double *)(iVar1 + 0x28));
        }
      }
```

   The shrink path only runs if the current width is **greater** than the base
   texture width. It multiplies by `1 - 0.3*dt`, then if the result fell below
   rest it snaps exactly back to `textureWidth*baseScale` (and the height to
   `textureHeight*baseScale`). If the sprite is already at or below rest,
   nothing happens.

10. Mouse outside every item: `DAT_009054b4` stays 0 and every item with
    `+0x30 != 0` runs the shrink path (step 9) until it is at rest. There is no
    separate "mouse outside" branch and no forced reset.

`param_1/param_2/param_3` of `FUN_0089f130` are unused; the function reads the
globals directly.

The companion `FUN_0089f05c` (`0x89f05c`) repeats exactly the same hit test and
layer rule but only answers "is the cursor over item with this id?"; it performs
no scaling (`0089f05c_FUN_0089f05c.c:10-23`).

### 9. Cursor and click events

`OnMouseMove = GLSceneViewer1MouseMove` (`analysis/TFORM1.dfm.txt:31`),
implemented at `0x8b992c`:

```c
// 008b992c_FUN_008b992c.c:9-10
  DAT_009054bc = in_stack_00000008;
  DAT_009054c0 = in_stack_00000004;
```

Disassembly of the whole handler:

```
008b992c  push ebp
008b992d  mov  ebp,esp
008b992f  add  esp,-0xc
008b9932  mov  [ebp-9],cl      ; Shift
008b9935  mov  [ebp-8],edx     ; Sender
008b9938  mov  [ebp-4],eax     ; Self
008b993b  mov  eax,[ebp+0xc]
008b993e  mov  [0x9054bc],eax
008b9943  mov  eax,[ebp+8]
008b9946  mov  [0x9054c0],eax
008b994e  ret  8
```

The hit test consumes `0x9054bc` as the horizontal coordinate and `0x9054c0`
as vertical, so for the port the observable contract is:

```
cursorX -> 0x9054bc     cursorY -> 0x9054c0
```

There is a discrepancy with the standard Delphi `TMouseMoveEvent` argument
order; see *Open questions*.

`OnClick = GLSceneViewer1Click` (`analysis/TFORM1.dfm.txt:30`), implemented at
`0x8b9954`, does nothing but set the latch:

```c
// 008b9954_FUN_008b9954.c:6
  DAT_009054c4 = 1;
```

No click coordinates are stored. The state machine consumes the latch on the
next frame and acts on `DAT_009054b4` computed in that same frame.

There is no keyboard navigation of menus. `0x8b98d0` is **not** a handler: it
lies in the string table (`analysis/tools/pe.py dump 0x8b98c0` shows
`s4\0…virus`, `s5\0…virus`). The only related keyboard code is the key-binding
loader `0x8b996c` (`keys.dat`) and the in-game ready gate, neither of which
selects a menu item.

### 10. Layer rules

* Manager layer is `1` by default (`00894904_FUN_00894904.c:21`).
* Layer `1`: every item with `+0x30 != 0` is hoverable, including items whose
  own `+0x34 == 2` if such an item is still in the list.
* Layer `2`: only items with `+0x34 == 2` and `+0x30 != 0` are hoverable.
  Layer-1 items behind a modal are ignored.
* Any other layer: nothing is hoverable.
* Entering a modal sets `+0x10 = 2` and saves the current hover id in `+0x14`
  (`008a60e0_FUN_008a60e0.c:2166-2167`; same pattern in `008a4914`,
  `008a4a04`, `008a5534`, `008a57a4`, `008a5a78`, `008a5ed4`).
* Closing a modal/About sets `+0x10 = 1` and removes all `+0x34 == 2` items
  with `FUN_0089498c` (`0089498c_FUN_0089498c.c:15-25`;
  `008a60e0_FUN_008a60e0.c:3244-3247`).
* Hiding a sprite with `0x894cb8` does **not** remove it from hit testing.

### 11. Main menu

The main menu is built in state `0x28` (welcome/marquee state) and becomes
interactive in state `0x29`. All five clickable items are at `x = 270`, scale
`1.2`, layer `1`, hoverable `1`:

```c
// 008a60e0_FUN_008a60e0.c:1950-1962
  FUN_008949d8(DAT_009054b0,0x10e,0xa0,1,0x33333333,0x3ff33333,1,(uint *)"deathmatch",2);
  FUN_008949d8(DAT_009054b0,0x10e,0xbe,1,0x33333333,0x3ff33333,1,(uint *)"team_deathmatch",3);
  FUN_008949d8(DAT_009054b0,0x10e,0xf0,1,0x33333333,0x3ff33333,1,(uint *)"set_up",7);
  FUN_008949d8(DAT_009054b0,0x10e,0x122,1,0x33333333,0x3ff33333,1,(uint *)"about",0xb);
  FUN_008949d8(DAT_009054b0,0x10e,0x154,1,0x33333333,0x3ff33333,1,(uint *)&DAT_008aaad0,0xc);
  FUN_008949d8(DAT_009054b0,0x1e0,0x1a4,1,0,0x3ff00000,0,(uint *)"glscene",1);
  FUN_008949d8(DAT_009054b0,10,0x1a4,1,0,0x3ff00000,0,(uint *)"ultimately",1);
  FUN_008949d8(DAT_009054b0,0xd2,0x1cc,1,0,0x3ff00000,0,(uint *)"copyright",1);
  FUN_008949d8(DAT_009054b0,0xfa,0x6e,1,0x33333333,0x3ff33333,0,(uint *)"select_more_players",0xd);
  FUN_008949d8(DAT_009054b0,0x106,0x6e,1,0x33333333,0x3ff33333,0,(uint *)"select_more_teams",0xe);
  FUN_00894cb8(DAT_009054b0,0xd);
  FUN_00894cb8(DAT_009054b0,0xe);
```

`DAT_008aaad0` is the string `"quit"` (`pe.py str 0x8aaad0`).

| Id | Label | x | y | Scale | Hoverable | Action |
|---:|---|---:|---:|---:|---|---|
| 2 | `deathmatch` | 270 | 160 | 1.2 | yes | start deathmatch or show 13 |
| 3 | `team_deathmatch` | 270 | 190 | 1.2 | yes | start team deathmatch or show 14 |
| 7 | `set_up` | 270 | 240 | 1.2 | yes | setup |
| 11 (`0xb`) | `about` | 270 | 290 | 1.2 | yes | About overlay |
| 12 (`0xc`) | `quit` | 270 | 340 | 1.2 | yes | terminate |
| 1 | `glscene` | 480 | 420 | 1.0 | no (`+0x30=0`) | none |
| 1 | `ultimately` | 10 | 420 | 1.0 | no | none |
| 1 | `copyright` | 210 | 460 | 1.0 | no | none |
| 13 (`0xd`) | `select_more_players` | 250 | 110 | 1.2 | no; sprite hidden | warning |
| 14 (`0xe`) | `select_more_teams` | 262 | 110 | 1.2 | no; sprite hidden | warning |

The three credit labels have `+0x30 = 0`: they are drawn (constructor sets
`Visible=1`) but never hovered or clicked. Ids 13/14 are additionally hidden by
`FUN_00894cb8` at menu build time. They are re-shown only while the mouse is
over id 2/3 and there are too few players/teams.

State `0x29` frame order:

```c
// 008a60e0_FUN_008a60e0.c:2060-2078
      FUN_00894cb8(DAT_009054b0,0xd);
      FUN_00894cb8(DAT_009054b0,0xe);
      FUN_008c1628();
      DAT_009054b8 = DAT_009054b4;
      FUN_0089f130(DAT_009054b4,extraout_EDX_83,extraout_ECX_x00105);
      if (DAT_009054c4 == '\0') {
        if (DAT_009054b4 == 2) {
          iVar6 = FUN_008b9bd4();
          if ((iVar6 < 2) && (FUN_00894c88(DAT_009054b0,0xd), DAT_009054b8 != 2)) {
            FUN_008c03fc((uint *)"s_neplayers.mp3");
          }
        }
        else if (((DAT_009054b4 == 3) && (iVar6 = FUN_008b9e20(), iVar6 < 2)) &&
                (FUN_00894c88(DAT_009054b0,0xe), DAT_009054b8 != 3)) {
          FUN_008c03fc((uint *)"s_neteams.mp3");
        }
      }
```

Consequences:

* The warning sprites 13/14 are hidden at the start of every frame and shown
  again after hover if still applicable; because rendering happens after the
  state machine, they remain visible while relevant.
* `DAT_009054b8` is the hover id of the **previous** frame, used only to avoid
  replaying the warning speech every frame.
* The click branch runs after hover, so it uses the hover id computed this
  frame.

Click actions (`008a60e0_FUN_008a60e0.c:2080-2179`):

```c
// 008a60e0_FUN_008a60e0.c:2080-2085
        case 2:
          iVar6 = FUN_008b9bd4();
          if (iVar6 < 2) {
            FUN_00894c88(DAT_009054b0,0xd);
          }
          else {
            DAT_0092cf94 = 0;
            uVar15 = FUN_0089496c(DAT_009054b0);
            DAT_00905354 = 0;
```

* Id 2, <2 players: show id 13 only, stay in menu.
* Id 2, otherwise: deathmatch; `DAT_0092cf94 = 0`, clear list, state 0,
  `FUN_008ba554`, `FUN_008bbfe8`, zero 12 player scores, fill the 0x3c900-byte
  overlay buffer with 0xff, free the marquee sprites (`FUN_008a295c`), play `menuclick.mp3`.
* Id 3: same with `FUN_008b9e20`, `DAT_0092cf94 = 1`, four team scores, id 14.
* Id 7:

```c
// 008a60e0_FUN_008a60e0.c:2156-2162
        case 7:
          uVar15 = FUN_008b9ae4();
          uVar15 = FUN_008a2b20(uVar15,...);
          DAT_00905354 = 0x2a;
          FUN_008a295c(uVar15,...);
          FUN_008c0468((uint *)"menuclick.mp3",0);
```

* Id 11 (`0xb`):

```c
// 008a60e0_FUN_008a60e0.c:2164-2170
        case 0xb:
          DAT_00905354 = 0x37;
          *(undefined4 *)(DAT_009054b0 + 0x10) = 2;
          *(int *)(DAT_009054b0 + 0x14) = DAT_009054b4;
          FUN_00894a58(DAT_009054b0,0x3c,0x1a,2,0,0x3ff00000,0,(uint *)"empty",1,0x158,0x208);
          FUN_008949d8(DAT_009054b0,0x40,0x1e,2,0,0x3ff00000,0,(uint *)"about_pic",1);
          FUN_008c0468((uint *)"menuclick.mp3",0);
```

* Id 12 (`0xc`):

```c
// 008a60e0_FUN_008a60e0.c:2171-2174
        case 0xc:
          FUN_008a295c(DAT_009054b4,...);
          FUN_0089496c(DAT_009054b0);
          FUN_0088392c(*(int *)(DAT_008c87b4 + 0x304),'\0');
          FUN_00859820();
```

`FUN_00859820` posts `WM_QUIT` if the application is active
(`00859820_FUN_00859820.c:9-11`).

### 12. About screen

State `0x37` builds nothing itself: the overlay was added by the main-menu
click (id 11). Two layer-2 items:

* `empty`: explicit size 520×344 at (60,26), scale 1.0, hoverable 0
  (`008a60e0_FUN_008a60e0.c:2168`; `0x208=520`, `0x158=344`).
* `about_pic`: material size from the table at (64,30), scale 1.0, hoverable 0
  (`008a60e0_FUN_008a60e0.c:2169`).

State `0x37` **does not call `FUN_0089f130`**:

```c
// 008a60e0_FUN_008a60e0.c:3239-3248
    case 0x37:
      FUN_008c1628();
      if (DAT_009054c4 != '\0') {
        DAT_009054c4 = '\0';
        DAT_00905354 = 0x29;
        FUN_0089498c(DAT_009054b0);
        *(undefined4 *)(DAT_009054b0 + 0x10) = 1;
        DAT_00908d80 = 0;
      }
```

Therefore the About picture has no hover scaling at all, and **any** click
anywhere in the viewer closes it (removes all layer-2 items, restores layer 1,
returns to state `0x29`). The marquee continues to spawn/move because
`FUN_008c1628` is still called.

### 13. Marquee

`FormCreate` fills the welcome string and the frame states create 81 sprite
slots. The text is `DAT_0092d378`; `FUN_008c1628` hard-codes its length as
`0x447` (1095) characters:

```c
// 008c1628_FUN_008c1628.c:86
  if (DAT_0092d334 < 0x447) {
```

State `0x28` creates the slots, 16×16, hidden, at (660,400):

```c
// 008a60e0_FUN_008a60e0.c:1971-2025
  (&DAT_0092d2e0)[uVar3] = 0;                    // slot free
  uVar5 = FUN_00803d80(...);
  (&DAT_0092d19c)[uVar3] = (int *)uVar5;
  fVar13 = 16.0;  FUN_00888cbc(...,fVar13);      // width
  fVar13 = 16.0;  FUN_00888ce4(...,fVar13);      // height
  iVar6 = 0x44250000;                           // 660.0
  FUN_0086cdb8(...,0,...,iVar6);
  iVar6 = 0x43c80000;                           // 400.0
  FUN_0086cdb8(...,1,...,iVar6);
  (**(code **)(*(...)+0x3c))(...,0);             // Visible := false
```

Loop bound `0x51` = 81 slots (`008a60e0_FUN_008a60e0.c:2028`). Slot 0 is then
given material `" "` (space), marked used, shown, positioned at (600,400),
given width/height 0, and the spawn counter is reset; the state becomes `0x29`
(`008a60e0_FUN_008a60e0.c:2029-2041`). Ghidra prints the first slot as
`DAT_0092d19c[0x24]/[0x11]`; the disassembly at `0x8a8853`/`0x8a8890` loads the
first pointer (`[0x92d19c]`).

Spawn (`FUN_008c1628`):

```c
// 008c1628_FUN_008c1628.c:95-96
    if ((*(float *)(*(int *)((&DAT_0092d19c)[uVar4] + 0x44) + 0x18) < _DAT_008c1aa4) &&
       (cVar2 = FUN_008c15e4(), ... cVar2 != '\0')) {
```

* A new glyph spawns when the most recently spawned sprite's current `x` is
  `< 640.0` (`_DAT_008c1aa4`, f32) and `FUN_008c15e4` finds a free slot
  (`008c15e4_FUN_008c15e4.c:9-18`, first zero in `DAT_0092d2e0[0..0x50]`).
* The glyph is the next character of `DAT_0092d378` at index
  `DAT_0092d334`, then the counter is incremented (`008c1628` lines `103-107`,
  `264-266`).
* First glyph spawns at `x = 650.0`:

```c
// 008c1628_FUN_008c1628.c:133-138
      if (DAT_0092d334 == 0) {
        iVar6 = 0x44228000;                 // 650.0f
        ...
        FUN_0086cdb8(position,0,...,iVar6);
```

* Later glyphs: `x = lastSprite.x + previousAdvance + kerning(currentChar)`:

```c
// 008c1628_FUN_008c1628.c:169-175
        fVar11 = (float)((float10)*(float *)(*(int *)((&DAT_0092d19c)[uVar4] + 0x44) + 0x18) +
                         (float10)_DAT_0092d33c + fVar10);
        ...
        FUN_0086cdb8(...,0,...,(int)fVar11);
```

  `_DAT_0092d33c` is the advance returned by the **previous** glyph
  (`008c1628_FUN_008c1628.c:243`). `fVar10` is the current glyph's kerning from
  `FUN_008c12c4`: `i → -5.0`, `j → -4.0`, `k → +3.0`, everything else `0.0`
  (disassembly at `0x8c12fa-0x8c1335`; decompiler loses the x87 return).
* `y = 400.0` for every glyph, then `y = 401.0` if the glyph is `'b'`; if the
  glyph is `'d'`, y is explicitly set back to 400.0 (`008c1628` lines
  `179-181`, `198-201`, `219-221`). Only `'b'` actually shifts the baseline by
  one pixel.
* Glyph metrics (`FUN_008c1384`, `0x8c1384`):
  * space: advance 9.0, width factor 1.0, height factor 1.0.
  * any other char: default advance 5.0, factors 5.0, then a table lookup over
    `DAT_009054cc` (count `DAT_009054c8`, stride 3 dwords: string, w, h).
    If found: `advance = 0.8*w - kerning`, width factor `w`, height factor `h`
    (`008c1384_FUN_008c1384.c:57-107`; table scan at `008c1439-0x8c1461`,
    `advance = 0.8*w - K` at `0x8c1488-0x8c1499`).
  * `'q'` multiplies the height factor by 0.85, `'b'` by 1.15, `'d'` by 1.1
    (`008c1384_FUN_008c1384.c:111-133`; ext80 constants below).
  * sprite size is `1.6 * widthFactor` by `1.6 * heightFactor`
    (`008c1628` lines `243-258`; `_DAT_008c1aa8` ext80 = 1.6).
* Movement and removal (`008c1628` lines `297-322`): every used slot moves
  `x -= 100.0 * dt`; if `x < -40.0`, the slot is marked free and the sprite is
  hidden. Both `100.0` and `-40.0` are f32 constants at `0x8c1ab4` and
  `0x8c1ab8`.
* Restart: when the counter has reached `0x447` and the last sprite's `x` is
  `< 100.0` (the **same** f32 `0x8c1ab4` used for speed), the counter is reset
  to 0 and spawning resumes from the beginning of the string
  (`008c1628` lines `276-285`). Old sprites keep moving and are removed
  individually by the `-40` rule.

`FUN_008c1628` is called from state `0x29` (`008a60e0:2062`) and state `0x37`
(About, `008a60e0:3240`), so the marquee runs behind the About overlay.

Port notes (`game/src/marquee.rs`):

* The text is the eight lowercase strings of `FormCreate`
  (`00895d90:83-106`, lengths 33, 208, 210, 215, 225, 60, 64, 80 = 1095 =
  `0x447`, which confirms the concatenation order). It includes the job
  descriptions after the welcome sentences.
* The glyph material is the one-character name (`a`..`z`, the `*_sa` pixel
  set, which only has capitals); `menu_items.dat` holds `a`..`z`, `0`..`9`
  with the metrics the table scan reads. Position is the sprite centre.
* The new glyph's advance is stored for the *next* spawn:
  `x_new = x_last + advance_last + kerning(new)`, with
  `advance = 0.8 * w - kerning(self)`; spaces advance 9.0 without kerning.
* Spaces are not drawn (material `" "` does not exist in the table; what the
  original shows for a 1.6x1.6 sprite without a texture is unknown).

### 14. Results, countdown, and where hover runs

`FUN_0089f130` is called only in these state cases:

| State | Meaning | Hover? | Evidence |
|---|---|---|---|
| `0x29` | main menu | yes | `008a60e0_FUN_008a60e0.c:2064` |
| `0x2a` | setup | yes | `008a60e0_FUN_008a60e0.c:2181` |
| `0x2b`…`0x35` | setup modals | yes | calls at `2547,2636,2806,2856,2906,2915,3001,3045,3089,3133,3177` |
| `7` | match over | yes | `008a60e0_FUN_008a60e0.c:1488` |
| `8` | round over / fire gate | yes | `008a60e0_FUN_008a60e0.c:1504` |
| `0x37` | About | **no** | `008a60e0_FUN_008a60e0.c:3239-3248` |
| `200`…`0xcc` | 3/2/1/go countdown | **no** | cases at `3388-3563` |

Match-over (state 7), built when `DAT_0092cf28 == 0`:

```c
// 008a60e0_FUN_008a60e0.c:1075-1079
        FUN_008949d8(DAT_009054b0,0x17c,0x172,1,0x9999999a,0x3ff19999,1,(uint *)"main_menu",20000);
        FUN_008949d8(DAT_009054b0,0x17c,0x186,1,0x9999999a,0x3ff19999,1,(uint *)"exit_program",0x4e21);
        uVar25 = 1;
        FUN_008949d8(DAT_009054b0,0xe6,100,1,0xcccccccd,0x3ff4cccc,0,(uint *)"congratulations",0x4e2a);
```

| Id | Label | x | y | Scale | Hoverable |
|---:|---|---:|---:|---:|---|
| 20000 (`0x4e20`) | `main_menu` | 380 (`0x17c`) | 370 (`0x172`) | 1.1 | yes |
| 20001 (`0x4e21`) | `exit_program` | 380 (`0x17c`) | 390 (`0x186`) | 1.1 | yes |
| 20010 (`0x4e2a`) | `congratulations` | 230 (`0xe6`) | 100 | 1.3 | no |

Round-over (state 8), built in the `else` branch when rounds remain. Winner
labels are added first, then the two buttons:

```c
// 008a60e0_FUN_008a60e0.c:1172-1173
        FUN_008949d8(DAT_009054b0,0x15e,0x15e,1,0x9999999a,0x3ff19999,1,(uint *)"main_menu",20000);
        FUN_008949d8(DAT_009054b0,0x15e,0x172,1,0x9999999a,0x3ff19999,1,(uint *)"exit_program",0x4e21);
```

| Id | Label | x | y | Scale | Hoverable | Evidence |
|---:|---|---:|---:|---:|---|---|
| 20000 | `main_menu` | 350 (`0x15e`) | 350 (`0x15e`) | 1.1 | yes | `008a60e0:1172` |
| 20001 | `exit_program` | 350 | 370 (`0x172`) | 1.1 | yes | `008a60e0:1173` |
| 20010 | `hit_the_fire_button` | 205 (`0xcd`) | 200 | 1.5, then animated | no (`+0x30=0`) | `008a60e0:1408,1504-1690` |

`hit_the_fire_button` is not hoverable, but state 8 rescales it every frame.
`FUN_00894c2c(id 20010, factor)` is called with
`factor = 0.03*sin((now - state_entry_time)*4.0) + 1.0`; the item's base scale
is 1.5, so the drawn scale is `1.5 * (1 + 0.03*sin(4t))`. Constants:
`0x8aa8a4`=4.0, `0x8aa9c8`=0.03 (x87 ext80), `0x8aa9d4`=1.0.

Round-over winner/score labels (all `+0x30 = 0`, so never hoverable):

| Id | Label | x | y | Scale | Evidence |
|---:|---|---:|---:|---:|---|
| 20012 (`0x4e2c`) | winner colour/name string | 225 (`0xe1`) | 117 (`0x75`) | 1.4 | `008a60e0:1130` |
| 20011 (`0x4e2b`) | `won_this_round` | 260 (`0x104`) | 120 (`0x78`) | 1.2 | `008a60e0:1131` |
| 20011 | `draw_game` | 265 (`0x109`) | 120 | 1.2 | `008a60e0:1136` |
| 20012 (`0x4e2c`) | `DAT_008aa95c` (team label) | 196 (`0xc4`) | 120 (`0x78`) | 1.2 | `008a60e0:1153` |
| 20013 (`0x4e2d`) | team number string | 266 (`0x10a`) | 124 (`0x7c`) | 1.2 | `008a60e0:1162` |
| 20014 (`0x4e2e`) | `won_this_round` (team) | 291 (`0x123`) | 121 (`0x79`) | 1.2 | `008a60e0:1163` |
| 20011 | `draw_game` (team) | 265 | 120 | 1.2 | `008a60e0:1168` |

Click handling in states 7 and 8 is identical and only recognises the two
buttons:

```c
// 008a60e0_FUN_008a60e0.c:1488-1514 (state 7)
      FUN_0089f130(uVar4,uVar16,uVar15);
      if (DAT_009054c4 != '\0') {
        DAT_009054c4 = '\0';
        if (DAT_009054b4 == 20000) {
          DAT_00905354 = 4;
          FUN_008c0468((uint *)"menuclick.mp3",0);
        }
        else if (DAT_009054b4 == 0x4e21) {
          FUN_0089496c(DAT_009054b0);
          FUN_0088392c(*(int *)(DAT_008c87b4 + 0x304),'\0');
          FUN_00859820();
        }
```

* `main_menu` (20000) → state 4, which tears the match down, clears menus and
  returns to state `0x28` (`008a60e0_FUN_008a60e0.c:1034-1043`).
* `exit_program` (20001) → clear menu, release the render context, post quit.
* Hover applies to both buttons in both result states, with the same
  multiplicative grow/shrink as the main menu; only their coordinates and base
  scale (1.1) differ.
* The result labels are hoverable because they use layer 1 and `+0x30 = 1`.
  The manager layer is still 1 at this point (no modal was opened).

The countdown labels `3/2/1/go` are added at (287,223) with scale 5.0 in states
200…203 (`008a60e0:3405,3446,3488,3530`) but those states do not call hover.

### 15. Freeing the marquee sprites `FUN_008a295c` (`0x8a295c`)

The function name in older specs ("hide menu sprites") is wrong. The body
calls the sprite's destructor slot `VMT-4` (`Destroy`) with `DL=1`, which is
Delphi's inlined `Free` (`FUN_00803b84` is exactly
`(**(code **)(*obj + -4))(obj,1)`), so the 81 marquee sprites are destroyed,
not hidden:

```c
// 008a295c_FUN_008a295c.c:12-27
  do {
    ...
    FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),(&DAT_0092d19c)[uVar1],...);
    ...
    (**(code **)(*(int *)(&DAT_0092d19c)[uVar1] + -4))((int *)(&DAT_0092d19c)[uVar1],1);
    local_8 = local_8 + 1;
  } while (local_8 != 0x51);
```

Disassembly confirms `call DWORD PTR [ecx-0x4]` at `0x8a29a8`
(`VMT-4` = `vmtDestroy`). It does **not** touch the menu-item list. The helper
call at `0x8a298b` (`FUN_00803d80(sceneList, sprite, 1)`) is not fully
identified; it is issued before the destroy.

It is called when permanently leaving the menu for the game (ids 2/3), for
setup (id 7) and for quit (id 12) (`008a60e0:2114,2152,2161,2173`). The About
transition (id 11) does not call it, so the marquee keeps running behind
About. Returning from setup goes to state `0x28` (`008a60e0:2212-2216`), which
rebuilds the menu and allocates a fresh set of 81 marquee sprites — consistent
with the old ones having been freed.

Related helpers: `FUN_00894c88` (show one id), `FUN_00894cb8` (hide one id),
`FUN_0089498c` (remove all `+0x34 == 2` items), `FUN_00894bf4` (remove one id),
`FUN_0089496c` (clear list).

### 16. Music on menu states (only transitions)

* Entering state `0x28`: if `DAT_0092d198 == 0`, start `dlz-i1rm.xm`; then
  clear the flag. Returning from setup sets the flag, so the track is not
  restarted (`008a60e0:1965-1969`; setup Back sets `DAT_0092d198 = 1` at
  `008a60e0:2215`).
* State `0x29`: if `BASS_ChannelIsActive() == 0`, call `FUN_008c0828`
  (random menu track); also plays `s_welcome.mp3` once after a delay when the
  welcome flag is set (`008a60e0:2043-2059`).
* About (`0x37`) does not change music.
* Round end: state 6 starts `antipa38.mod` when another round follows, or
  `s_winner.mp3` on match end (`008a60e0:1113,1074`). State 7 later plays
  `crowd.mp3` after a timer (`008a60e0:1476-1483`). These are screen-transition
  cues, not menu hover.

## Constants

All values read with `analysis/tools/pe.py`.

| Address | Type | Value | Meaning |
|---|---|---|---|
| `0x8948b8` | f32 | `2.0` (`0x40000000`) | divisor converting width/height to half-size for the centre position |
| `0x894b84` | f32 | `2.0` | same, explicit-size add |
| `0x89f3cc` | ext80 | `0.3` | hover grow/shrink rate per second |
| `0x89f3d8` | **f32** | `1.0` (`0x3f800000`) | `1.0` added/subtracted in the per-frame factor |
| `0x89f3dc` | ext80 | `1.05` | hover cap multiplier |
| `0x8c8a44` | f64 | frame `dt` (seconds) | `00896c10_FUN_00896c10.c:27` |
| `0x8c1aa4` | f32 | `640.0` | marquee spawn when last glyph x < 640 |
| `0x8c1aa8` | ext80 | `1.6` | marquee sprite size = 1.6 × glyph metrics |
| `0x8c1ab4` | f32 | `100.0` | marquee speed px/s; also restart threshold |
| `0x8c1ab8` | f32 | `-40.0` | marquee removal threshold |
| `0x8c1590` | ext80 | `0.8` | glyph advance = `0.8 * tableWidth - kerning` |
| `0x8c15a8` | ext80 | `0.85` | `'q'` height factor multiplier |
| `0x8c15c0` | ext80 | `1.15` | `'b'` height factor multiplier |
| `0x8c15d8` | ext80 | `1.1` | `'d'` height factor multiplier |
| `0x8c12c4` | f64 returns | `-5.0`/`-4.0`/`+3.0`/`0.0` | kerning for `i`/`j`/`k`/other |

The result/main-menu scales are Delphi doubles passed as two words:
`0x3ff19999/0x9999999a` = 1.1, `0x3ff33333/0x33333333` = 1.2,
`0x3ff4cccc/0xcccccccd` = 1.3, `0x3ff66666/0x66666666` = 1.4,
`0x3ff80000/0` = 1.5, `0x40140000/0` = 5.0, `0x3ff00000/0` = 1.0.

## Original quirks

1. **Hover is multiplicative per frame and capped on width only.** A frame with
   a large `dt` grows the sprite much more than a small `dt`; the cap snaps both
   dimensions only when the width crosses it.
2. **The hit box never grows.** It is always `+0x18/+0x1c * baseScale`, so a
   fully grown sprite (1.05×) has a hit box 5 % smaller than its drawn size.
3. **Hoverable and visible are independent.** `+0x30` gates hover;
   `sprite.Visible` gates drawing. `FUN_00894cb8` hides a sprite but leaves it
   hoverable/clickable if `+0x30` is set.
4. **All overlapping items grow, but only the last one is returned.** The id is
   a single global overwritten in list order.
5. **No mouse-out reset.** Leaving an item starts a multiplicative shrink, and
   the exact rest size is restored only after the width crosses below it.
6. **The About screen has no hover and no per-item click.** Any click anywhere
   closes it.
7. **Credits and warning labels are drawn but not clickable** (`+0x30 = 0`).
8. **The main-menu warning sprites are technically hoverable=0**, so even when
   shown they can never steal the hover id.
9. **`_DAT_0092d340 = 2.5` is written in state 0x28 and never read** (only
   assignment in the export: `008a60e0:2037`).
10. **Marquee `'b'` shifts y by +1; `'d'` is explicitly reset to 400.0**, so
    only `'b'` actually moves.
11. **The restart threshold and the scroll speed are the same constant 100.0**
    (`0x8c1ab4`).
12. **Sprite positions are plain f32.** The `(int)` casts in the Ghidra text
    (constructor and marquee) are not conversions; the code stores `fstp dword`
    (`0x894839`, `0x8c19f9`).
13. **`FUN_0089f130`'s own arguments are ignored**; it reads the global manager,
   cursor and layer directly.

## Open questions

1. **Mouse axis ABI.** The hit test treats `0x9054bc` as horizontal and
   `0x9054c0` as vertical. The handler at `0x8b992c` stores its 5th stack
   argument in `0x9054bc` and its 4th in `0x9054c0`. With the normal Delphi
   `TMouseMoveEvent` order `(Sender, Shift, X, Y)` and right-to-left stack
   pushes — confirmed by the call-site pushes at `0x8a2b84-0x8a2ba8` — the 4th
   argument is `X` and the 5th is `Y`, which would swap the axes. The layout of
   the setup header (all items at the same y, x varying) and the vertical main
   menu only make sense if `0x9054bc` is the horizontal cursor. A live mouse
   capture (or the original GLScene/event declaration for this build) is needed
   to explain the discrepancy. The port should use `mouse_x` against item
   `+0x08` and `mouse_y` against `+0x0c`, matching the hit-test code.
2. **GLScene centring** is library behaviour, not visible in the Ghidra export.
   The class is `TGLHUDSprite` (VMT-0x2c → class name `0x88e54c`), a subclass
   of `TGLSprite`, whose render quad is `±Width/2, ±Height/2` around
   `Position`. The constructor's `Position = topLeft + size/2` therefore makes
   `Position` the centre. A visual capture of a 1.05× hovered label would
   confirm the pixel result.
3. **The material search loop** at `0089468c:54-65` loses its compare result in
   the decompilation. The disassembly suggests "stop at the material whose name
   equals `param_8`". The fallback index if no name matches is not clear.
4. **Exact `menu_items.dat` hit metrics** (`+0x18/+0x1c`) for every label are
   not decoded here; doc `02_config_data_assets.md` should carry the table.
   Without them the port cannot reproduce the exact hit boxes or the 5 % cap
   (which uses the texture sizes, a different table).
5. **`DAT_0092d340 = 2.5`** is written but never read in the export; its
   intended purpose is unknown.
6. **Whether `FUN_00803d80` returns a sprite whose `Visible` default is true**
   is not proven; the constructor explicitly sets it to 1 at line 85, which
   hides the question.
7. **`FUN_008a295c` destroys the marquee sprites** (`VMT-4` = `Destroy`, i.e.
   inlined `Free`). The helper call immediately before it
   (`FUN_00803d80(sceneList, sprite, 1)` at `0x8a298b`) is not fully identified;
   it may remove the sprite from a scene list. A live object-count or a
   destructor breakpoint would confirm whether the sprites are freed or just
   detached.

8. **Marquee space sprites.** Spaces get a 1.6x1.6 sprite with material `" "`,
   which has no texture in `menu_items.dat`; the port draws nothing.

## Port impact

Relevant Rust: `game/src/ui.rs` (`HoverState`, `MainMenu`, `SetupScreen`,
`label_scaled_from_centre`), `game/src/marquee.rs`, `game/src/app.rs`.

* `HoverState` applies the multiplicative step once per tracked item per
  frame, caps at 1.05 and snaps back to 1.0 like the original. It clamps `dt`
  to 0.1 s (the original feeds the raw cadencer delta); untracked items are at
  rest, so tracking only hovered items is equivalent.
* Hit boxes use the `menu_items.dat` table times the base scale, never the
  animated size. The port also uses the table as the layout box of the drawn
  label and for the hover cap, where the original uses the texture size
  (`+0x10/+0x14`); labels are drawn at their natural ink size (see
  `TRACKING.md`), so the two are not proven equal.
* `MainMenu::hover` returns the first hit; the original returns the last. The
  five menu rows never overlap, so the result is identical.
* `label_scaled_from_centre` matches the original: the sprite centre is fixed
  and growth is symmetric about it.
* The marquee is the original 81-slot sprite scroller (`marquee.rs`, section
  13): the 1095-character text, `menu_items.dat` metrics, 1.6x sprite size,
  kerning, 100 px/s, restart below x = 100. It restarts whenever the menu is
  re-entered from setup or a match (state `0x28`), not after About, and keeps
  scrolling behind the About overlay.
* The marquee glyph sprites stretch the whole 32 px glyph canvas to
  `1.6 * table size`, which equals the `0.85` glyph scale used elsewhere.
* The setup screen's clickable value items (bonus, speed, start position,
  score limit, flags, sounds) are scale `1.0` and hit-tested with the exact
  table size of the *currently shown* material (`bottom_values`); header
  labels and the stereo glyphs are `1.1`.

## Legacy-matching complexity

* `marquee.rs`: the deferred advance (`x_new = x_last + advance_last +
  kerning(new)`), the `'b'` baseline shift, the restart threshold equal to the
  scroll speed and the 81-slot pool are forced by the original's layout of
  proportional glyph sprites. A simpler equivalent (draw the whole string with
  one pen offset) would only match the glyph spacing if the metrics were
  applied in the same way, so the slot model is kept; the pool size could be a
  `Vec` without any visible change.
* `HoverState`: per-frame multiplicative growth with a snap at the cap and at
  rest is dt-dependent in the original (about 10 frames to the cap at 60 fps);
  a time-based tween would feel different at other frame rates.

## Implementation checklist

Numbers the Rust port must reproduce exactly:

1. Item anchor `(x,y)` is the **top-left** of the resting sprite. Stored sprite
   centre is `(x + fullW/2, y + fullH/2)` (f32, no truncation) where
   `fullW = textureWidth * baseScale`, `fullH = textureHeight * baseScale`.
   Never recompute position on resize; growth is about that centre.
2. Per frame, for every item with `+0x30 != 0`:
   * `factor = 1.0 + 0.3 * dt` (f32 result after multiplying current f32 size).
   * hovered: `w *= factor; h *= factor;`
     if `w > 1.05 * textureW * baseScale`:
     `w = float(1.05 * textureW * baseScale)`,
     `h = float(1.05 * textureH * baseScale)`.
   * not hovered and `w > textureW * baseScale`:
     `w *= (1.0 - 0.3 * dt); h *= (1.0 - 0.3 * dt);`
     if `w < textureW * baseScale`:
     `w = float(textureW * baseScale)`,
     `h = float(textureH * baseScale)`.
   * otherwise leave unchanged.
3. Hit box: `x < mx < x + hitW * baseScale` and
   `y < my < y + hitH * baseScale`, strict, where `hitW/hitH` come from
   `menu_items.dat` (`+0x18/+0x1c`), **not** from the drawn or animated size.
4. Layers: manager layer 1 → any item with hoverable byte set; layer 2 → only
   items with item layer 2 and hoverable byte set; other → none. Hidden sprites
   are still hit-tested.
5. Hover id = last hit in list order, or 0. Every hit item grows; every
   non-hit item with `+0x30 != 0` shrinks.
6. Main-menu ids: 2, 3, 7, 11, 12 at `(270,160/190/240/290/340)`, scale 1.2.
   Warning ids 13/14 at `(250,110)/(262,110)`, scale 1.2, hoverable 0, hidden.
   Credits ids all 1 at `(480,420)/(10,420)/(210,460)`, scale 1.0, hoverable 0.
7. About: state 0x37, layer 2, `empty` 520×344 at (60,26), `about_pic` at
   (64,30); no hover; any click closes.
8. Result buttons: match-over `(380,370)/(380,390)`, round-over
   `(350,350)/(350,370)`, both scale 1.1, ids 20000/20001. Hover runs in both
   states. 20000 → main menu, 20001 → quit. Winner labels are hoverable 0.
9. Marquee: see section 13; implemented in `game/src/marquee.rs`.
10. Click latch is a one-bit flag consumed on the next frame; no click position.

## Functions documented

* `0x89468c` `FUN_0089468c` — menu item constructor.
* `0x894904` `FUN_00894904` — menu manager constructor.
* `0x89496c` `FUN_0089496c` — clear list.
* `0x8949d8` `FUN_008949d8` — append item.
* `0x894a58` `FUN_00894a58` — append item with explicit width/height.
* `0x894b88`, `0x894bb8` — remove head / remove at index.
* `0x894bf4` `FUN_00894bf4` — remove by id.
* `0x894c2c` `FUN_00894c2c` — rescale by id.
* `0x894c88`, `0x894cb8` — show/hide by id.
* `0x89498c` — remove all layer-2 items.
* `0x8945d0` — menu_items.dat metric lookup.
* `0x89f130` `FUN_0089f130` — hover/hit/scale.
* `0x89f05c` `FUN_0089f05c` — hit test by id.
* `0x8b992c` `FUN_008b992c` — mouse move.
* `0x8b9954` `FUN_008b9954` — click latch.
* `0x8a295c` `FUN_008a295c` — free/destroy the 81 marquee sprites.
* `0x8a60e0` `FUN_008a60e0` — menu construction, main menu, About, results,
  countdown (cited ranges only).
* `0x8c1628` `FUN_008c1628` — marquee spawn/move/remove.
* `0x8c15e4` `FUN_008c15e4` — free marquee slot.
* `0x8c1384` `FUN_008c1384` — glyph metrics.
* `0x8c12c4` `FUN_008c12c4` — glyph kerning.
* `0x895d90` `FUN_00895d90` — FormCreate menu/marquee setup.
* `0x896c10` `FUN_00896c10` — frame `dt` and call order.

## Unverified claims

* `0x9054bc` holds cursor X and `0x9054c0` cursor Y. The hit-test consumption
  is proven; the mapping from VCL `MouseMove` arguments is contradicted by the
  standard ABI and needs a live capture.
* `TGLHUDSprite`/`TGLSprite` renders around `Position` (centre anchoring). This comes from
  GLScene library source, not the Ghidra export; the executable only shows
  `Position = topLeft + size/2` and size-only resizing.
* The sprite `Visible` setter is vtable `+0x3c`; this is inferred from the
  constructor and the show/hide helpers. The separate helper `FUN_00803d80`
  used at construction and at marquee destruction is not fully identified.
* The material-name search loop's exact exit/fallback semantics, because the
  decompiler dropped the compare condition.
* `FUN_00804cb4(&DAT_0092d378, 8)` concatenates the eight welcome strings; the
  1095-character length is proven by the `0x447` check, the concatenation
  mechanism is inferred.
* The `menu_items.dat` per-label hit sizes and texture sizes are not decoded in
  this document.
* `0x8b98d0` is not a function; it is inside the string table. No keyboard menu
  handler exists.
