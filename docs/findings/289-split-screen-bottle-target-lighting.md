# 289: 3-4 player split-screen bottle throw target flash (dynamic rider lighting)

Status: current
Checked: 2026-12-17

Branch `main`, started 2026-12-17.

## Goal and acceptance

In the original PS2 game, when a human player holds a Bottle (`rider->x6390 == 4`) and another
rider is within throw range (`30 deg` cone, `65` units), that target rider blinks bright red in the
attacker's viewport. This works in 1P and 2P, but does not appear in 3P or 4P split-screen.

Audit of the retail pipeline shows that the bottle-targeting and red-flash logic **already runs**
in 3-4 player split-screen:

- `func_00154058` (`src/unsorted/00154058.c`) calls `func_00154E10` when `state->x6390 == 4` and
  sets `other->x7B90 = 1` and `other->x7B94 = state`.
- `func_0014DB38(index)` (`src/unsorted/00148F60.cpp`, called per viewport by `func_00215B68` via
  `D_0029DA94(i)`) already runs `if (D_004B25A0.x288 >= 2) func_0011C540(D_002AF2C0, index);`.
- `func_0011C540` calls `func_0012D660(rider, index, blend)` (`src/unsorted/0012D660.c`), which
  checks `other && Not3(other) && (id == -1 || id == other->x7988)` (so only the targeting human's
  viewport sees the flash) and blinks `v = (v.x * 4.0f, 0, 0)` (6 frames on / 6 frames off) into
  `rider->x792C->x20` and `rider->x1E40.x16D4->x20`.

The only reason the red flash is invisible in 3-4P is a PS2 hardware-limit downgrade in
`func_002167C0` (`src/unsorted/00215B68.c`):

```c
if (func_0023D608() >= 3) {
    func_0022F870(0, (void *)0x70000000);
}
```

`func_0022F870(0, ...)` (`src/unsorted/0022F870.c`) overwrites scratchpad VU1 program slots
`0x70000140` (`D_1050`, lit + clipped) and `0x70000144` (`D_12F0`, lit + unclipped) with unlit
programs `D_1638` and `D_6F0`. Because the unlit programs ignore dynamic per-object lighting/tint
(`x20`), the red blinking flash (as well as normal sun/shadow rider lighting) is discarded in 3-4P.

Goal: keep the lit VU1 programs (`D_1050` / `D_12F0`) always active in **3-4 player split-screen**
(no extra settings row), leaving 1P, 2P, and 1-2P deterministic state traces untouched:

1. **Patch `func_002167C0` in `src/unsorted/00215B68.c` via `port/patches_effects.py`:**
   disable the `if (func_0023D608() >= 3) { func_0022F870(0, (void *)0x70000000); }` downgrade so
   `D_1050` and `D_12F0` remain active in 3-4P, restoring both the retail per-viewport red blinking
   bottle target flash and dynamic rider lighting.

Acceptance:

- `python tools/check.py docs` passes.
- `dhd_core.wasm` and `build/host64-exe/dhd64.exe` build cleanly (built manually by owner).
- Manual 3-player and 4-player verification: when any human player holds a Bottle and aims within
  range of another rider, that target rider blinks bright red in the targeting player's quadrant
  only.

Out of scope: 1-player and 2-player modes (already use `D_1050` / `D_12F0`), simultaneous multi-player
bottle lock-on tracking (`other->x7B94` is a single pointer in retail 2P as well), and online rooms.

## Progress

- [x] 2026-12-17: audited bottle target pipeline (`00154058.c`, `00154E10.c`, `00148F60.cpp`
  `func_0014DB38`, `0011C540.c`, `0012D660.c`, `00215B68.c` `func_002167C0`, `0022F600.c`,
  `0022F870.c`, `port/hle/vu1_mesh.inc`) and drafted finding 289
- [x] 2026-12-17: confirmed with owner (always ON in 3-4P, no settings row) and patched
  `00215B68.c` in `port/patches_effects.py`
- [x] 2026-12-17: owner built `dhd64.exe` and verified bottle target red blinking flash in 3-4P split-screen

## Decisions

- **Always ON in 3-4P (no settings row).** 1-player and 2-player modes never entered the `>= 3`
  branch, so 1-2P state traces stay byte-identical and players always get the retail bottle target
  flash and dynamic rider lighting in 3-4P.
- **Restore retail lit VU1 programs (`D_1050` / `D_12F0`) instead of building a custom 2D/HUD
  reticle.** The entire retail bottle-targeting and per-viewport red-flash pipeline (`func_00154058`
  -> `func_0014DB38` -> `func_0011C540` -> `func_0012D660`) already runs for all 3-4 players; only
  `func_0022F870(0, ...)` in `func_002167C0` suppressed it by swapping out the lit VU1 shaders.
  Skipping that downgrade restores both the exact retail red blinking flash and dynamic rider
  lighting with a one-line patch.

## Surprises

- **Bottle targeting itself was never disabled in 3-4P.** Even in retail 3-4P, `func_0012D660` was
  still computing the red blinking color every frame for each viewport and writing it to
  `rider->x792C->x20`, only for `func_002167C0`'s `func_0022F870(0, ...)` VU1 shader downgrade
  (`D_1050`/`D_12F0` -> unlit `D_1638`/`D_6F0`) to discard it.

## Result

Done. Keeping the lit VU1 programs (`D_1050` / `D_12F0`) active in `func_002167C0` (`00215B68.c`
via `port/patches_effects.py`) restores both the retail per-viewport red blinking bottle target
flash and dynamic rider lighting in 3-player and 4-player split-screen without affecting 1-2 player
modes or deterministic state traces.
