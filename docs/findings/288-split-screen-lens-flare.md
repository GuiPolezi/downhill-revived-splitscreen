# 288: 3-4 player split-screen lens flare

Status: current
Checked: 2026-12-17

Branch `main` from `dbdd1fef`, started 2026-12-17.

## Goal and acceptance

In the original PS2 game, 1-player and 2-player races render sun and pickup lens flares (sun disc,
halo, and 16 ghost rings via VU1 overlay A program `0x26D8` and per-frame Z-buffer occlusion probes):

- `func_00229050` (`src/unsorted/00228BE8.c`) already initializes the flare draw objects
  `D_00723A80[i]` and `D_00723A10[i]` via `func_00225DB0(p, i)` for all `i < func_0023D608()` (all
  4 viewports), using each quadrant's center and dimensions (`func_0023D618`, `func_0023D650`).
- All flare buffers (`D_00720270[4]`, `D_00720280[4]`, `D_00720290[4][74]`, `D_00723A10[4]`,
  `D_00723A80[4]`, `D_0072DC00[4][74]`, `D_00720110[][4]`) are already sized for 4 viewports, and
  `func_001B40A0` already calls `func_00228328(i)` for every active viewport.
- However, two retail player-count gates disable lens flare in 3-4 player split-screen:
  1. `func_00228328` (`src/unsorted/00228328.c`): `if (func_0023D608() >= 3) return 0;` skips
     projecting flare sources and issuing Z-buffer occlusion probes for all 3P and 4P viewports.
  2. `func_00228090` (`src/unsorted/00228090.c`): `if (*count < 74 && func_0023D608() < 4)` skips
     collecting particle/pickup flare sources in 4P.

Goal: re-enable retail lens flare in **3-4 player split-screen** behind a live setting under
**REVIVED SETTINGS > Game** (leaving 1P, 2P, and deterministic tool runs untouched):

1. **Allow flare projection and Z-probes at 3-4 players** (`func_00228328` in
   `src/unsorted/00228328.c` via `port/patches_effects.py`): change
   `if (func_0023D608() >= 3) return 0;` to
   `if (func_0023D608() >= 3 && !port_fx_split_lens_flare()) return 0;`.
2. **Allow particle/pickup flare collection at 4 players** (`func_00228090` in
   `src/unsorted/00228090.c` via `port/patches_effects.py`): change
   `if(*count<74 && func_0023D608()<4)` to
   `if(*count<74 && (func_0023D608()<4 || port_fx_split_lens_flare()))`.
3. **Live toggle in REVIVED SETTINGS > Game:** `split_lens_flare` / `DHD_SPLIT_LENS_FLARE`
   (`3-4P Lens Flare:`) in `port/render/settings/src/table.rs`, `port/hle/pc_settings.c`,
   `port/host/phone.c`, and generated `port/hle/settings_table.h` (`default: "1"`, `builtin: "0"`
   so deterministic tool runs and state traces stay byte-identical).
4. **Preserve Graphics > Performance > `Lens Flare:` (`DHD_LENS_FLARE`) interaction:** `func_00226588`
   continues to control whether the 16 ghost rings are drawn (`base[5] = port_fx_lens_flare() ? 18 : 2`),
   and 1P-only Sun Glow (`func_00238740` / `func_002388F0`, gated `< 2` even in retail 2P) stays
   untouched.

Acceptance:

- `python tools/check.py docs` passes.
- `cargo test -p dhd_settings` (`settings_table_h_is_current`, `web_corpus_json_is_current`) passes.
- `dhd_core.wasm` and `build/host64-exe/dhd64.exe` build cleanly (built manually by owner).
- Manual 3-player and 4-player verification on a sunny track (e.g. Red Pass or Mt. Midoule): sun
  disc, halo, and ghost rings appear in each quadrant when facing the sun, occlude cleanly behind
  terrain/objects, stay clipped inside each quadrant, and respond live to the `3-4P Lens Flare:`
  toggle under **REVIVED SETTINGS > Game** (and Graphics > Performance > `Lens Flare:`).

Out of scope: 1-player and 2-player lens flare (already retail), 1P-only Sun Glow (`func_00238740`
/ `func_002388F0`), and online rooms.

## Progress

- [x] 2026-12-17: audited retail lens flare pipeline (`00228BE8.c` `func_00229050`, `00225DB0.c`,
  `00228090.c`, `00228328.c`, `002286F8.c`, `00226588.c`, `0022E9A0.c`, `00238740.c`, `002388F0.c`,
  `port/gs/gs.c`) and drafted finding 288
- [x] 2026-12-17: confirmed design choices with owner (default ON / builtin OFF, patch both
  `00228328.c` and `00228090.c`, place under `REVIVED SETTINGS > Game` as `3-4P Lens Flare:`)
- [x] 2026-12-17: added `split_lens_flare` (`DHD_SPLIT_LENS_FLARE`) in `table.rs`, `pc_settings.c`,
  `phone.c`, regenerated `settings_table.h` / `web_corpus.json`, and patched `00228328.c` and
  `00228090.c` in `port/patches_effects.py`
- [x] 2026-12-17: owner built `dhd64.exe` and verified sun lens flare and pickup flare particles in 3-player and 4-player split-screen

## Decisions

- **Reuse the retail per-viewport lens flare pipeline with zero new buffers.** All flare arrays
  (`D_00720270`, `D_00720280`, `D_00720290`, `D_00723A10`, `D_00723A80`, `D_0072DC00`, `D_00720110`)
  are already 4-viewport arrays in retail EE RAM, `func_00229050` already runs `func_00225DB0` for
  all `func_0023D608()` viewports, and `port/gs/gs.c`'s deferred Z-read queue (`MAX_DEFERRED = 256`)
  handles per-viewport `sceGsExecStoreImage` probes without colliding.
- **Default ON (`default: "1"`, `builtin: "0"`) under `REVIVED SETTINGS > Game` as `3-4P Lens Flare:`.**
  Matches `3-4P Minimap:` and `3-4P Split Times:` while keeping deterministic tool runs and state
  traces retail-identical.
- **Patch both `00228328.c` (`>= 3`) and `00228090.c` (`< 4`).** Gives full 1P/2P lens flare parity
  (sun + particle/pickup flares) in both 3-player and 4-player split-screen.
- **Leave 1P-only Sun Glow (`func_00238740` / `func_002388F0`) untouched.** Retail disables Sun Glow
  at `func_0023D608() >= 2` (even 2P does not have it), and its buffers (`D_00759790`) are not
  4-viewport.

## Surprises

*(None yet.)*

## Result

Done. Sun and pickup/particle lens flares (`00228328.c` and `00228090.c` via
`port/patches_effects.py`) and the live `3-4P Lens Flare:` toggle (`split_lens_flare` /
`DHD_SPLIT_LENS_FLARE` under `REVIVED SETTINGS > Game`, default ON, builtin OFF) are built and
verified in 3-player and 4-player split-screen without affecting 1-2 player modes or deterministic
state traces.
