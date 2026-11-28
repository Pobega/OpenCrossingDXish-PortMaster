# OpenCrossingDXish-PortMaster

<p align="center">
  <img src="docs/logo.svg" alt="OpenCrossing Anbernic" width="640">
</p>

<p align="center">
  <a href="https://github.com/Pobega/OpenCrossingDXish-PortMaster/releases"><img src="https://img.shields.io/github/v/release/Pobega/OpenCrossingDXish-PortMaster?include_prereleases&color=4ea83a" alt="latest release"></a>
  <a href="https://github.com/TechProGabe/OpenCrossing-Anbernic"><img src="https://img.shields.io/badge/fork%20of-OpenCrossing--Anbernic%20v0.6.0-3b82f6" alt="fork of OpenCrossing-Anbernic"></a>
  <img src="https://img.shields.io/badge/device-Anbernic%20H700-8a5526" alt="device: Anbernic H700">
  <img src="https://img.shields.io/badge/disc-vanilla%20GAFE01%20only-lightgrey" alt="vanilla GAFE01 disc">
</p>

> **This is a community Quality-of-Life fork** of **[TechProGabe/OpenCrossing-Anbernic](https://github.com/TechProGabe/OpenCrossing-Anbernic)** (based on `v0.6.0`). For the main upstream project, hardware support updates, and core renderer work, see [upstream](https://github.com/TechProGabe/OpenCrossing-Anbernic).

**OpenCrossingDXish-PortMaster** brings true-to-spirit *Animal Crossing Deluxe* quality-of-life improvements to the native PortMaster (`armhf`) GameCube port while preserving **100% vanilla USA (`GAFE01`) disc compatibility** and **100% vanilla Dolphin `.gci` save compatibility**. Almost every gameplay change can be toggled individually in the in-game Options menu (`Game` tab).

## What's Different in This Fork

### Museum & Blathers Overhaul
- **Blathers Fossil Assessment** (`Game -> Fossil ID`: `After 15` / `Always` / `Off`, default `After 15`): Once you've donated 15 items to the museum, Blathers earns his certification (complete with a custom two-page announcement) and assesses fossils on the spot — no more mailing them to the Farway Museum.
- **Multi-Donate & Batch Fossil Assessment** (`Game -> Batch donate`, default `On`): Press **Y** in the donation menu to mark multiple bugs, fish, paintings, and fossils at once. Donating a single item keeps the original handover animation and dialogue, and batch donations still trigger wing completions and the 120-exhibit Museum Model reward.
- **Donation Filter**: Already-donated exhibits and forged paintings are automatically filtered out when selecting items for Blathers.

### Town Ordinances
- **Post Office e-Reader Terminal Ordinances** (`Game -> Ordinances`, default `On`): Use the e-Reader Terminal in the Post Office to enact a Town Ordinance for **20,000 Bells** (repealing is free):
  - **Early Bird**: Shops open earlier and villagers wake up earlier.
  - **Night Owl**: Tom Nook's and Able Sisters stay open later and villagers stay up later.
  - **Beautiful Town**: Stops cockroaches from spawning in your house and cuts down on weeds.
  - **Bell Boom**: Boosts item buy and sell prices around town.
- **Per-Town Sidecar Storage**: Active ordinances are saved in a `land_id`-keyed sidecar file (`save/card_a/ordinance.ini`) synced with Gyroid saves. Your `.gci` files remain 100% vanilla Dolphin-compatible and ordinances never leak across towns or memory cards.

### Animal Island Without a GBA
- **Solo Island Visits** (always on): Kapp'n waits at the dock without needing a Game Boy Advance or Link Cable connected, so you can name and visit Animal Island anytime.

### Everyday Quality of Life
- **New Bug & Fish Catch Alert** (`Game -> Catch alert`: `Both` / `Museum` / `Journal` / `Off`, default `Both`): Celebrates brand-new species with a fist-pump and fanfare, and reminds you when you catch something you haven't donated to the museum yet (chains cleanly into full-pocket swap/release and ignores fishing trash).
- **Native `"In Catalog"` Badge at Tom Nook's** (`Game -> Catalog tag`, default `On`): Displays a native in-game `"In Catalog"` nameplate pill above the dialogue box when inspecting furniture, clothing, wallpaper, or carpets you already own.
- **Auto-Merge Bell Bags** (`Game -> Merge bells`, default `On`): When your wallet is full, picking up Bell bags automatically merges loose bags in your pockets (up to 30,000 Bell bags) and frees slots without triggering the full-pocket swap prompt.
- **Shake Trees While Holding Tools** (`Game -> Tool shake`, default `On`): Shake trees without putting away your net, fishing rod, or shovel first.
- **Indoor Letter Multi-Select & Discard** (always on): Multi-select read letters (without attached presents) indoors and throw them away all at once.

### Display & Options Menu
- **True Aspect Ratio Viewport** (`Video -> Aspect`: `Auto` / `4:3` / `3:2` / `16:9`, default `Auto`): Switch between full-panel `Auto` or exact letterboxed/pillarboxed aspect ratios with matching 3D projection and frustum culling.
- **Scrollable Options Menu**: Smoothly scrolls the expanded `Game` tab while keeping upstream's 5-tab (`Video` / `Audio` / `Input` / `Game` / `Perf`) layout.

## Install

You need a PortMaster-capable device (muOS, Knulli, NextUI, and friends) and your own dump of **Animal Crossing (USA)**, game ID `GAFE01`. `.iso`, `.gcm`, and `.ciso` all work. PAL and Japanese discs are not supported.

1. Grab `AnimalCrossing-ac-gc-armhf.zip` from the [Releases](../../releases) page and unzip it.
2. Copy the `ports` folder to the root of your SD card (merge it if one already exists).
3. Copy `Animal Crossing.sh` into `ROMS/Ports/`.
4. Put your USA `GAFE01` disc image in `ports/ac-gc/rom/`.
5. Launch **Animal Crossing** from the Ports menu.

**Upgrading from upstream `OpenCrossing-Anbernic`?** Back up `save/`, then replace the `AnimalCrossing` binary inside your existing `ports/ac-gc/` folder — your `rom/`, `save/`, and `settings.ini` stay intact.

The first launch is slow while it builds the shader cache. After that it starts quickly. Saves, settings, and logs live in `ports/ac-gc/`. On Knulli that folder is `/userdata/roms/ports/ac-gc/`.

## Devices

Every H700 Anbernic uses the same chip, so one build runs on all of them.

| Device | Screen | Status |
|---|---|---|
| RG35XX / RG40XX / RG34XX / RG28XX (H700 family) | 640×480 / 720×480 | Tested on H700 |
| RG CubeXX | 720×720 | Untested, expect letterboxing |

Older RG35XX models won't work. Other 32-bit `armhf` PortMaster handhelds may work if their firmware ships compatible 32-bit GLES3 libraries.

## Troubleshooting

When reporting a bug with this fork's QoL features, please open an issue on this repository (not upstream) and attach `ports/ac-gc/log.txt` (plus `crash.log` if it crashed).

- **"No game disc image found" or "Wrong game version":** Your disc image is missing from `ports/ac-gc/rom/` or isn't the vanilla USA `GAFE01` release.
- **No audio:** Quit and launch again. The first start after install can occasionally come up silent.
- **Can't walk:** Devices without an analog stick get D-pad walking automatically. You can also toggle **D-pad walks** in Options (`Select`) → `Input`.
- **Wrong resolution:** Panel size is detected at launch, and `Video -> Aspect` lets you pick `Auto`, `4:3`, `3:2`, or `16:9`. To force a custom resolution, uncomment `window_width` and `window_height` in `ports/ac-gc/settings.ini`.
- **Modded stock OS:** Select and Menu are swapped for all PortMaster games there (`Menu` opens Options and `Select+Start` quits).

## FAQ

**Are saves compatible with upstream `OpenCrossing-Anbernic` and Dolphin?**
Yes, 100% in both directions. `sizeof(Save_t) == 0x242A0` is enforced at compile time, and Town Ordinances live in a separate `ordinance.ini` sidecar file instead of modifying the `.gci` format.

**Does this require an Animal Crossing Deluxe patched ISO?**
No — this fork works strictly with a **vanilla USA `GAFE01`** disc image and adapts Deluxe's pure-code quality-of-life improvements without requiring external mod assets.

**Do the NES games work?**
Yes, powered by [fixNES](https://github.com/FIX94/fixNES) from upstream. Hold `L1 + R1 + R2` to return to your room. Plain NES items load `.nes` ROMs placed in `ports/ac-gc/nes_roms/`.

**Why does the gyroid say "I am currently processing data" and refuse to save?**
Just like on GameCube, finish Tom Nook's part-time chores (or chat with villagers until one remembers you) to unlock saving.

## Branches & Building

- `deluxe-qol` *(default branch)*: The 11-commit QoL stack on top of upstream `v0.6.0` (`62428b9`), kept clean and modular so individual features can be cherry-picked or submitted upstream.
- `main`: Clean mirror of upstream `TechProGabe/OpenCrossing-Anbernic`.

To cross-build the 32-bit `armhf` handheld binary in Docker/Podman:

```bash
docker run --rm --platform linux/arm/v7 \
  -v "$PWD":/work \
  debian:bookworm bash /work/pc/build-armhf-docker.sh
```

The binary is written to `pc/build-armhf/bin/AnimalCrossing`. See [BUILDING.md](BUILDING.md) for desktop builds and more details.

## Credits

- **[TechProGabe/OpenCrossing-Anbernic](https://github.com/TechProGabe/OpenCrossing-Anbernic)** (maintained by [TechProGabe](https://github.com/TechProGabe) and [Dia2809](https://github.com/Dia2809)) — the upstream Anbernic/PortMaster port this fork is built on.
- **Animal Crossing Deluxe** (`ACGC-Deluxe-PC-Port`) — inspiration and reference for the quality-of-life features ported here.
- **[ACreTeam/ac-decomp](https://github.com/ACreTeam/ac-decomp)** — the C decompilation of Animal Crossing.
- **[flyngmt/ACGC-PC-Port](https://github.com/flyngmt/ACGC-PC-Port)** — the original PC port and GX-to-OpenGL layer.
- **[Dia2809/ACGC-PC-Port](https://github.com/Dia2809/ACGC-PC-Port)** — Linux support, OpenGL ES renderer, and ARM port work.
- **[FIX94/fixNES](https://github.com/FIX94/fixNES)** — NES emulator behind the in-game NES furniture.

## Legal

This is an unofficial fan project. It isn't affiliated with or endorsed by Nintendo. Animal Crossing and related names are Nintendo trademarks, used here only to describe what this works with. No game assets, disc contents, or original code are included. You need your own legally obtained copy of the game.
