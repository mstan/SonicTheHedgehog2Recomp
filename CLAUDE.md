# CLAUDE.md — SonicTheHedgehog2Recomp

This repository owns the Sonic 2 implementation and release. The shared
`segagenesisrecomp` framework is a pinned submodule. Development can pass
`--engine PATH` to the shared build command or set `GENESIS_RECOMP_ROOT` in
CMake explicitly.

→ **`segagenesisrecomp/CLAUDE.md`** — read this first.
→ **`segagenesisrecomp/PRINCIPLES.md`** — the 25 rules.
→ **`segagenesisrecomp/DEBUG.md`** — debug-ring inventory and TCP commands.

## What's in this repo

- `CMakeLists.txt` — calls the shared `GenesisTitle.cmake` entry point.
- `title.json` — title sources, resources and distribution data.
- `game/` — all Sonic 2 adapters, mods, campaign/characters/menu/video, ROM
  configuration, annotations and pinned `s2disasm/` source disassembly.
- `tests/`, `docs/` — game-specific validation and feature ledgers.
- `tools/` — Sonic-2-specific probes (game_state, quick_status, ring_filter,
  vbla_breakdown, vint_audit, divergence_diff, check_dispatch_misses,
  _pause_both, _2p_*).
- `PLAN-divergence-diff.md` — older planning doc.

Build through `segagenesisrecomp/tools/build_title.py --title . --rom IMAGE
--build-dir BUILD`. Quick/HLE is the development default; `--profile release`
selects optimized release builds and `--execution lle` names the LLE build.
Native Z80 and its counted fallback are provided by the engine. Desktop
netplay remains enabled by the title manifest; Android netplay is explicitly
off (`netplay_android: false`).

Disc containers and ISO reads use `segacd.owned_media` from the engine's
`tools/` directory. Direct source converters use the pinned engine by default;
`GENESIS_RECOMP_ROOT` can select an explicit development engine checkout.
Staged, frozen and Android converters receive that same engine package.

## Workspace layout

Game-specific implementation belongs HERE, never in the engine repository.
The shared engine owns mechanisms and exposes title-data contracts. Legacy engine
game directories are not precedent for new game-specific framework code.
See `docs/REPOSITORY_OWNERSHIP.md`. Sonic 2 does not consume Sonic 1 code.
Place the owner ROM at `game/sonic2.bin`; generated C belongs under the build
directory. Never commit ROMs, extracted artwork or local Ghidra databases.

## Engine commit order (PRINCIPLES.md #20)

1. Merge shared engine changes to its default branch first.
2. Pin this title to the actual merged default-branch commit, then merge the
   Sonic 2 change. Do not commit a pin to an engine side branch.
