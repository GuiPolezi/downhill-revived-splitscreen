# 287: 3-4 player split-screen checkpoint split-time board

Status: current
Checked: 2026-12-17

Branch `feat/checkpoint-split-delta` from `main`, started 2026-12-13.

## Goal and acceptance

In the original PS2 game, 1-player and 2-player races already display a 4-row checkpoint
split-time board in the top-left of each player's viewport when crossing a checkpoint
(`func_0017C010` -> `func_0017C2A0` -> `func_0017C638` -> `func_0017C168`, with 3D HUD panel
`obj->x117C` / `obj->xF84`):

- Row 1 shows the overall race leader's elapsed time (`M:SS:CC`) and cursive rider name logo
  (including AI riders, via `D_0043EEC0[0]`).
- Rows 2-4 show the next three riders' split deltas (`+SS:CC`) behind the overall leader and
  their rider name logos.
- In 3-4 player split-screen (`D_004B25A0.x288 >= 3`), the HUD asset (`case_1FA4` ->
  `func_00176090`) is still loaded for every player, and `func_0017C010` still triggers on
  checkpoint crossings, but three `< 3` gates prevent it from populating, positioning, and drawing.

Goal: re-enable the original PS2 checkpoint split-time board in **3-4 player split-screen only**
(1P and 2P already have it and stay untouched):

1. **Populate the split-time board at 3-4 players** (`func_0017C2A0` in `src/unsorted/0017C2A0.c`):
   allow `D_004B2828[0] >= 3` when `port_fx_split_delta()` is enabled, comparing against the
   overall race leader (`D_0043EEC0[0]`, including AI).
2. **Position and scale `obj->x117C` for 3-4P quadrants** (`func_00176A80` in
   `src/unsorted/00176A80.c`): when `D_004B25A0.x288 >= 3 && arg0->x1310 > 0 && port_fx_split_delta()`,
   call `func_00176930(arg0, arg0->x117C, arg0->x11F0, ...)` tuned for a 3-4P quadrant so it
   sits cleanly in the top-left without overlapping the center minimap, rank, or boost meter.
3. **Update and draw the board in the 3-4P HUD loop** (`func_00176ED8` in
   `src/unsorted/00176ED8.c`): in the 3-4P `else` branch, run
   `if (obj->x1310 > 0) { func_0017C638(obj); --obj->x1310; }` when `port_fx_split_delta()` is
   enabled (and ensure `obj->x117C->x4 = 0` when disabled so toggling OFF mid-popup hides it
   immediately).
4. **Live toggle in REVIVED SETTINGS > Game:** `split_delta` / `DHD_SPLIT_DELTA` in
   `port/render/settings/src/table.rs` (`default: "1"`, `builtin: "0"` so deterministic tool runs
   and state traces stay byte-identical).

Acceptance:

- `python tools/check.py docs` passes.
- `dhd_settings` tests (`settings_table_h_is_current`, `web_corpus_json_is_current`) and
  `python port/tools/test_runtime.py` pass.
- `dhd_core.wasm` (`strict link: ok`, `offset scan: clean`) and `build/host64-exe/dhd64.exe` build
  cleanly.
- Manual 3-player and 4-player verification (with AI and without AI): crossing a checkpoint pops
  up the original 4-row split board (`M:SS:CC` for 1st, `+SS:CC` for 2nd-4th + rider name logos)
  in the top-left of each quadrant, slides out cleanly after ~5 s, does not overlap the 3-4P
  minimap or boost meter, and respects the live `REVIVED SETTINGS > Game` toggle.

Out of scope: 1-player and 2-player HUDs (already have the retail board), custom non-retail
layouts, and online rooms.

## Progress

- [x] 2026-12-13: audited retail 1P/2P checkpoint split-time board (`00175A78.c` `case_1FA4`,
  `0017C010.c`, `0017C2A0.c`, `0017C638.c`, `00176A80.c`, `00176ED8.c`) and confirmed owner
  preferences (3-4P only, reuse retail 4-row UI, compare against overall leader including AI)
- [x] 2026-12-13: verified `func_0017C168` (`0017C168.c`), `func_0017C130` (`0017C130.c`), `func_00176090` (`00176090.c`), and `func_0019F210` (`notify` already fires for all 4 players `u < 4`); confirmed 3-4P quadrants share 1P's 4:3 aspect ratio so `x1288 = 0.9f` slides rows to `-13.0f`
- [x] 2026-12-13: added `split_delta` (`DHD_SPLIT_DELTA`, default ON, builtin OFF) in `table.rs`, `pc_settings.c`, `phone.c`, regenerated `settings_table.h`, and patched `0017C010.c`, `0017C2A0.c`, `00176A80.c`, and `00176ED8.c` in `port/patches_effects.py`
- [x] 2026-12-17: built `dhd64.exe` and verified in 3P and 4P split-screen (with live `3-4P Split Times:` toggle ON/OFF)

## Decisions

- **Reuse the retail PS2 4-row checkpoint split-time board instead of building a custom 2D popup.**
  Unlike the 2P minimap (whose disc asset lacked P3/P4 markers), the retail split-time board
  (`obj->x117C`, `func_0017C2A0`, `func_0017C638`) already loads for all 4 players (`case_1FA4`),
  already supports 4 rows (`M:SS:CC` for overall leader + `+SS:CC` for 2nd-4th with cursive rider
  name logos), and already compares against the overall race leader including AI (`D_0043EEC0[0]`).
- **3-4P only, with a live `REVIVED SETTINGS > Game` toggle (`split_delta` / `DHD_SPLIT_DELTA`,
  `default: "1"`, `builtin: "0"`).** 1P and 2P already have the retail board and stay untouched.

## Surprises

- **The disc's HUD asset only ships `0x1FA4` split boards for players 0 and 1, and `case_1FA5`/`case_1FA6`
  in `00175A78.c` only initialized name/digit UV tables for `players[0]` and `players[1]`.**
  As a result, `players[2]` and `players[3]` had `xF84 == 0` and never displayed the split board.
  Patching `00175A78.c` so `case_1FA4` also creates `Link`s for `players[2]` (from `index == 0`)
  and `players[3]` (from `index == 1`), and `case_1FA5`/`case_1FA6` also populate `players[2]` and
  `players[3]`, enables the board on all 4 quadrants.
- **Unscaled 1P `x11F0` (`-22.0, 19.65, 7.24`) clipped off the left edge of 3-4P quadrants.**
  In 3-4P, the quadrant camera is narrower at depth `19.65` than 1P's `focal=277` view. Adjusting
  the 3-4P offset in `func_00176A80` to `{x11F0[0] + 3.5f, x11F0[1] * 1.40f, x11F0[2] * 0.65f}`
  scales the board down to match 2P vertical split (`findings4_2.PNG`), shifts the times cleanly
  onto the screen, and places it below the top checkpoint bonus banner.

## Result

Done (`dbdd1fef`). The retail 4-row checkpoint split-time board (`00175A78.c`, `0017C010.c`,
`0017C2A0.c`, `00176A80.c`, `00176ED8.c` via `port/patches_effects.py`) and live `3-4P Split Times:`
setting (`split_delta` / `DHD_SPLIT_DELTA` under `REVIVED SETTINGS > Game`) are built and verified
in 3-player and 4-player split-screen without affecting 1-2 player modes or deterministic state
traces.
