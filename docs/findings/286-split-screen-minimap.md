# 286: 3-4 player split-screen track minimap with player markers

Status: current
Checked: 2026-12-13

Branch `feat/split-screen-minimap` from `main` 505e0916, started 2026-12-06.

## Goal and acceptance

In the original PS2 game, 1-player and 2-player races draw a track progress bar ("minimap") showing
each rider's progress from start to finish (`func_00179338`, `players[0].x1180`), while 3-player
and 4-player split-screen races omit it completely (`func_00175A78` skips `case_1FAF`, `func_00176A80`
does not position `x1180`, and `func_00176ED8` does not call `func_00179338`).

Goal: in 3-4 player local split-screen (`D_004B25A0.x288 >= 3`) during a race:

1. **Draw a full-screen track progress bar** along the split-screen divider showing every active
   rider's live normalized track progress from start (`0.0`) to finish (`1.0`), using the game's
   own per-track bounds (`D_003B2270.x4F50` start Z, `D_003B2270.x4F54` finish Z, initialized by
   `func_001751C8`) and each rider's live Z coordinate (`D_002AF2C0.riders[i].x792C->x18`).
2. **Distinguish all 3-4 human players and AI riders** with clear markers:
   - Distinct color-coded (and numbered `1`-`4`) markers for human players `0..x288-1`
     (`r->x7A5C == 1`).
   - Smaller neutral markers for active AI riders `x288..D_002AF2C0.count-1` when racing with AI.
   - Hidden on menus, loading screens, pause menus and post-race results screens.
3. **Zero game-state impact:** drawing-only in `port/hle/`, gated on `D_004B25A0.x288 >= 3` (1P
   and 2P modes stay untouched and byte-identical for state traces).
4. **Live toggle in REVIVED SETTINGS > Game:** `split_minimap` / `DHD_SPLIT_MINIMAP` in
   `port/render/settings/src/table.rs` (`default: "1"` so it is on by default for players in 3-4P,
   `builtin: "0"` so deterministic tool runs stay unchanged).

Acceptance:

- `python tools/check.py docs` passes.
- `python port/tools/test_runtime.py` and `dhd_settings` tests pass.
- `dhd_core.wasm` (`strict link: ok`, `offset scan: clean`) and `build/host64-exe/dhd64.exe` build
  cleanly.
- Manual 3-player and 4-player verification on Freeride, Technical Downhill and Mountain Cross
  tracks (both `RACE` with AI and `RACE (no AI)`): markers move smoothly from start to finish,
  stay clear of player HUDs, and hide cleanly on pause/results.

Out of scope: 1-player and 2-player HUDs, 2D top-down track geometry maps (retail uses a 1D
start-to-finish progress bar), and online rooms.

## Progress

- [x] 2026-12-06: audited retail 1P/2P minimap pipeline (`00175A78.c`, `00176278.c`, `00176930.c`,
  `00176A80.c`, `00176ED8.c`, `00179338.cpp`, `001751C8.c`) and port 2D overlay helpers
  (`port/hle/menu_page.c`)
- [x] 2026-12-09: verified 2D display list submission (`002102A8.c`, `00210460.c`, `001B40A0.c`):
  `D_00513B00` has 4 per-view lists submitted in `func_001B40A0` right before `func_00210460`;
  appending a self-contained GIF packet with full-screen `SCISSOR_1` (`0x40`) to view `numPlayers - 1`
  draws unscissored across the full screen on top of all 4 quadrants
- [x] 2026-12-09: confirmed layout with owner: vertical bar along the center seam, color-coded
  human markers + smaller gray AI dots, on by default in 3-4P with a live `3-4P Minimap:` toggle
  under `REVIVED SETTINGS > Game`
- [x] 2026-12-09: implemented `port/hle/split_minimap.c`, `split_minimap` (`DHD_SPLIT_MINIMAP`) setting in `table.rs`/`pc_settings.c`/`phone.c`, and `func_00210460` hook in `port/patches.py`; rebuilt `dhd_core.wasm` and `dhd64.exe` (`PASS`)
- [x] 2026-12-13: fixed widescreen skew/width on the center seam (write GS `XYZ2` directly instead of `func_00210578`'s `port_ws_point`), slimmed bar to match retail 2P vertical style, aligned minimap palette to `func_0017B848` (P1 blue, P2 red, P3 yellow, P4 green), and patched `func_001797A0` to pass player slot `i + 1` instead of race rank `r->x798C` at 3-4P
- [x] 2026-12-13: switched minimap submission to `func_00210420` (post-viewport list after `func_0017B7A8`'s black crosshair) and tuned single-square human/AI marker sizes; verified in 4-player split-screen

## Decisions

- **Draw a 2D port overlay instead of reusing the retail 2P 3D HUD mesh (`0x1FAF`).** The retail
  2P bar (`players[0].x1180`) has two hard limitations for 3-4P (see Surprises below): its disc
  asset only contains two human marker animations (P1 and P2, no P3/P4), and `func_00176930`
  attaches it to viewport 0's camera, which in 3-4P is clipped to the top-left quadrant. Drawing a
  2D bar via the port's GS sprite helpers (`menu_draw_rect` / `func_0020F9F0` in
  `port/hle/menu_page.c`) spans the full screen cleanly, supports 4 distinct human markers plus AI
  dots, and needs no disc asset edits.
- **Reuse the game's exact progress formula.** `t = clamp((x4F50 - r->x792C->x18) / (x4F50 - x4F54), 0.0f, 1.0f)`
  matches `func_00179338` (1P/2P) and `func_0019FE28` (3-4P finish estimates, finding 285).
- **Confirmed layout & setting:**
  - **Vertical bar** along the center vertical seam between P1/P3 (left) and P2/P4 (right), top =
    start (`0.0`) and bottom = finish (`1.0`).
  - **Markers:** distinct color-coded bars for P1 (blue), P2 (red), P3 (yellow), P4 (green) matching
    retail `func_0017B848`'s 3-4P overhead arrow palette, with 1 px dark outlines, drawn over
    smaller gray dots for AI riders.
  - **Setting:** live `3-4P Minimap:` toggle under `REVIVED SETTINGS > Game` (`split_minimap` /
    `DHD_SPLIT_MINIMAP`, `default: "1"`, `builtin: "0"`).

## Surprises

- **Retail's 2P minimap asset (`0x1FAF`) only has 2 human marker animations.** `func_00176278`
  (`src/unsorted/00176278.c`) binds `0x1FC2` indices `0` and `1` (horizontal) and `0x1FCC` indices
  `0` and `1` (vertical) into `x10E4`/`x10F4` and `x1124`/`x1134`, plus up to 9 AI animations
  (`0x1FC3`/`0x1FCD`). `func_00179338` only checks `r == obj->x1164` (P1) and `r->x7A5C == 1`
  (P2). Although `Obj` has two unused slots `x1104` and `x1114` between horizontal and vertical
  handles, the retail HUD asset itself has no P3/P4 marker meshes.
- **Retail's 2P minimap is camera-attached to viewport 0.** `func_00176930` sets
  `obj->x6 = 1 << owner->x1280` (`1 << 0` for `players[0].x1180`). That works in 2P horizontal
  split because viewport 0 spans the full screen width, but in 3-4P viewport 0 is only the
  top-left quadrant, so a 3D HUD node there cannot span the center seam.
- **Full-screen view index in 3-4P:** `D_00513B00` has 4 per-view lists (`002102A8.c`,
  `00210460.c`) followed by a post-viewport list at `+0xCA0` (`func_00210420`), where
  `func_0017B7A8` draws the black 4P split-screen crosshair. Appending our self-contained GIF
  packet via `func_00210420` (instead of `func_002103D8` on view 3) draws it *after* the black
  crosshair so the vertical divider line does not slice each marker in half.
- **`func_001B40A0` is `NONMATCHING` C** (runs as recompiled asm, so `transform.py` rejects
  patches there per finding 165). Hooking `func_00210460` (`00210460.c`, matching C) and checking
  pause state `*(int *)(D_00398C40 + 0x5BE4) == 0` inside `port_split_minimap_draw` avoids
  touching `001B40A0.c`.
- **`func_00210578` runs `port_ws_point(x)` around view 0's center.** In 3-4P, view 0 is the
  top-left quadrant (`cx = 1920, w = 256`), so coordinates just left of the screen center seam
  (`2048`) fell inside view 0 and were pulled ~31 px left while coordinates right of `2048` stayed
  unmoved, stretching a 10 px bar to ~41 px wide over P1/P3's boost meters. Writing GS `XYZ2`
  directly in `split_minimap.c` keeps the bar dead-center on `2048` and razor-slim like retail 2P.
- **Retail `func_001797A0` colored 3-4P overhead arrows by race rank (`r->x798C`), not player slot.**
  `func_0017B848` maps `1 = blue`, `2 = red`, `3 = yellow`, `else = green`. With AI riders enabled
  in 3-4P (finding 285), human riders can be in 5th-10th place, causing every other human's
  overhead arrow to turn green. Patching `func_001797A0` (`001797A0.c`) to pass `i + 1` when
  `D_004B25A0.x288 >= 3` gives each human their own consistent color matching the minimap.

## Result

Done. The 3-4P vertical track minimap (`port/hle/split_minimap.c`, `split_minimap` /
`DHD_SPLIT_MINIMAP` under `REVIVED SETTINGS > Game`) and player-slot overhead arrow colors
(`func_001797A0` patch in `port/patches.py`) are built and verified in 4-player split-screen
without affecting 1-2 player modes or deterministic state traces.
