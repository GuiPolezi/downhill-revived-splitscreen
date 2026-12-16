# Downhill Revived — Split-Screen Edition

**[Português (Brasil)](README.md)** · English

A local multiplayer fork of **[Downhill Revived](https://github.com/skuza-oss/downhill-revived)**, the PC port of *Downhill Domination* (PlayStation 2, Incognito Entertainment / SCEA, 2003).

> **Original Project:** Based on **[skuza-oss/downhill-revived](https://github.com/skuza-oss/downhill-revived)** (**v0.8.13**) by **Skuza**.  
> If you want the official version, Discord, or support, visit the **[original repository](https://github.com/skuza-oss/downhill-revived)** · **[Official Releases](https://github.com/skuza-oss/downhill-revived/releases/latest)** · **[Players' guide](docs/PLAYING.md)**.

---

## Why I made this fork

In the original PS2 version of *Downhill Domination*, playing with friends on the same screen was very limited:
- **2-player Arcade** only had **13 maps**, so you could not play the full game together.
- **3–4 player split-screen** only had **5 tracks**, **no AI racers**, and no Career or Arcade modes.

I made this fork so you can play the **full game in local split-screen** with friends and family—with all race tracks, full AI opponents, and (planned) local Career and Arcade modes.

---

## What's New in This Fork

### Already Done
- **All 24 Race Tracks Unlocked in 3–4 Player Mode**  
  You can now pick any of the 24 race tracks in 3–4 player mode, both in the main menu and in the pause menu (`NEW LEVEL`), without needing to change your save file.
- **AI Racers in 3–4 Player Mode**  
  You can now choose between `RACE` (with AI) and `RACE (no AI)` in 3–4 player Single Event. Empty spots on the starting line are filled with AI riders based on the track type:
  - **Freeride:** 10 riders total
  - **Technical Downhill:** 8 riders total
  - **Mountain Cross:** 6 riders total
- **Fixed 3–4 Player Start Line, Race Results & 4P Crashes**  
  Human players are placed properly at the start of the race, unfinished AI riders get accurate estimated times on the results screen, and the 4-player with-AI crashes/freezes (Red Pass FR, Mt. Quintanaroo FR, Zorkovaska MX, Mt. Liddellroch MX) are fixed.
- **Toggleable Skymaps in 3–4 Player Mode**  
  Added a live `3-4P Skymaps` toggle under `OPTIONS → REVIVED SETTINGS → Game` (`split_skymap`) to draw sky backgrounds in 3–4 player split-screen (disabled on PS2 due to hardware limits).
- **Vertical Track Minimap & Matching Overhead Arrows in 3–4 Player Mode**  
  Added a slim vertical start-to-finish progress bar along the center seam with single-square color-coded markers for P1 (blue), P2 (red), P3 (yellow), P4 (green) and smaller gray squares for AI riders, plus a live `3-4P Minimap` toggle under `REVIVED SETTINGS → Game` (`split_minimap`, on by default). Also fixed 3–4P overhead player arrows so each player keeps their matching color even when AI riders are ahead.

---

## Known Issues & Roadmap

Tracked on **[Trello](https://trello.com/b/o1cmVnPZ/downhill-revived-splitscreen)**:

### Known 4-Player Bugs
*(No open 4-player crashes or bugs.)*

### Planned Features
- **Split-Time / Checkpoint Delta UI** *(in progress)*: Show a time difference popup when players pass a checkpoint.
- **Local Multiplayer Player Names:** Custom player names in local split-screen (entry, overhead HUD, post-race results, and Career leaderboard).
- **Split-Screen Career & Arcade Modes:** Play Career, Super Career, and Arcade in local multiplayer.
- **Local Career Points & Ending:** Keep track of points after each race and show the final leaderboard cutscene at the end.

---

## Original Features (from Downhill Revived)

Everything from Skuza's Downhill Revived is still here:
- Modern PC graphics (Direct3D 12, Vulkan, or Metal), 60+ fps (up to 240 fps), high resolution (1x–8x), and widescreen support.
- `REVIVED SETTINGS` in the in-game `OPTIONS` menu, sharp text, Unlock All, movies, memory card saves, texture packs, mouse menu support, and Discord Rich Presence.
- Works with most controllers (Xbox, DualSense, DualShock 4, Switch Pro, 8BitDo, etc.) and keyboard.
- Online races for 2–10 players (experimental).

Full feature list and guide: [docs/PLAYING.md](docs/PLAYING.md).

---

## Downloads & Building

I will add a **downloadable release** here once I finish adding the features I want.

For now, you can build it from source (you will need your own **USA disc `.iso` / `SCUS-97177`**; no game files are included in this repo):
1. Follow the build steps in [docs/BUILDING.md](docs/BUILDING.md).
2. Select your USA `SCUS-97177` ISO the first time you start the game.

---

## Legal Notice

- This is an unofficial fan project. It is not made or supported by Sony Interactive Entertainment, Incognito Entertainment, or anyone who owns the rights to the game.
- This repository has **no game files**: no disc image, no game code, no textures, no sound, no music, no movies, and no BIOS. You must use your own copy of the USA disc (`SCUS-97177`).
- If you enjoy this port, please consider supporting **Skuza** on **[Ko-fi](https://ko-fi.com/skuza)**.

---

## Credits & Licence

- Original port and decompilation by **Skuza** and contributors.
- Built using PCSX2, ps2sdk, SDL, wgpu, WABT, libmpeg2, OpenGOAL, splat, objdiff, decomp.me, and others ([docs/CREDITS.md](docs/CREDITS.md)).
- Licensed under **[GPL-3.0-or-later](LICENSE)**. The original game, its data, names, and trademarks belong to their owners.
