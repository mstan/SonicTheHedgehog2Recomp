# SonicTheHedgehog2Recomp

## Optional sound driver

**Mods -> Audio -> Clone Driver + Mega PCM** enables an experimental alternate
sound driver for local play. It is off by default and prepares music, effects
and samples automatically from your verified Sonic 2 ROM. Restart after
changing drivers; disable it and restart before netplay. See
[sound driver setup and build notes](docs/SOUND_DRIVER_MODS.md).

**Mods -> Sound** offers separate **Shared Themes**, **Sonic 2 Campaign**, and
**2-Player Competition** sections. Choose Stock or a matching Sonic 2 prototype
arrangement for each stage, and cross-game versions for applicable shared
themes. Imports are verified and shared with compatible tracks and games.
See [music choices and donor setup](docs/EVENT_MUSIC.md).

**Mods -> Presentation -> High refresh rate** offers 120 Hz, 144 Hz and Display
refresh interpolation with either sound driver. Supported camera and actor
movement includes imported characters and party overlays; unsafe scenes use
completed images.
This adds one tick of visual latency while simulation and audio keep their
original rate.

## Save states

Open **Escape -> Save states**, choose slot 1–9, and save or load.
Press **Shift+F1–F9** to quick save. Hold **F1–F6** or **F9** for 1.5 seconds
to quick load, or hold **Ctrl+F7/F8** for slots 7 and 8. With a 3-button
controller layout, press **LB** to save slot 1 and hold **RB** to load it.
The loading progress bar fills during the hold. Releasing early cancels it.

Files are
`native_save_<slot>.bin` beside the executable. Quicksaves capture the next
completed gameplay tick, including the full party, campaign session and
widescreen objects. Levels, paused gameplay and special stages are supported;
menus/loading/results are not save points. Loads can start from the title.

Keep the matching build and character/mod/video setup. Incompatible or damaged
states are rejected before changing the game. Old machine-only quickstates
are not compatible. Campaign SRAM remains the portable zone/act save format.
Campaign quickstates must use the same selected campaign path; they rewind
only the active slot, without overwriting other slots or immediately writing
SRAM. These features are local-only.

## Optional Sonic 3-style save menu

In **Mods -> S3&K**, enable **Sonic 3-style Save Menu** and select your
supported stock or Sega Classics Steam Sonic 3 & Knuckles ROM. This is disabled by default and
independent of the Knuckles character option. The donor supplies menu artwork;
Sonic 2 remains the running game.

Choose **1 PLAYER** on the title screen for eight save files, **No Save**, and
**Delete**. Files retain the zone and act, Chaos Emeralds, completion, and P1's
lives/continues at campaign checkpoints. Completed files use Up/Down to choose
any of the 20 acts (including Metropolis Act 3), cycling through CLEAR and
Emerald Hill through Death Egg, and
keep newly earned Emeralds. Portraits show the current Options roster; actual
characters come from Options. Left/Right selects a card, A/C/Start opens it,
and B returns. Delete uses Robotnik's Yes/No sign: Left confirms, Right or B
cancels; A/C/Start also confirms.

Occupied cards use numbered `ZONE 01` through `ZONE 11` captions and thumbnails
decoded from your Sonic 2 ROM. There are no stage-name, act, file-number or
character-arrow labels. A completed card starts with TV static and `CLEAR`;
Up/Down picks a replay act and reveals its image. Cycling past either end returns
to CLEAR; changing cards resets the temporary choice. Opening CLEAR without
choosing resumes the file's stored destination. No extracted artwork is bundled.
Changing cards or replay acts plays native Sonic 2 menu feedback inspired by
Sonic 3; idle and blocked selections stay silent.

The bottom lives/continue icons always depict Sonic, independent of Options.
Counters are saved with act/zone progress, Emerald awards and completion, not
on every frame or life change. Loading restores those checkpoint values; a
zero-life checkpoint restarts with three lives. No Save keeps native 3/0 defaults.
Older version-1 campaign files load with 3 lives and 0 continues. The next changed
checkpoint writes version 2, preserving the previous file as `.bak`; merely
opening an old file does not rewrite it. All seven Emeralds appear only when all
seven were collected: completion and Emerald collection are separate flags.

The mod's **Campaign SRAM** picker selects an existing Sonic 2 campaign save
anywhere on disk. Saves load from and write back to that selected file, with a
previous-revision `.bak` beside it. The picker starts empty on a fresh install;
the first save creates **`sonic2-campaign.srm`** beside the executable and
remembers its path. **No Save** creates no file. Paths inside the game folder
are stored relative to the executable, so moving the folder keeps them working;
external files retain their full paths. **Clear selection** returns to the
default destination and preserves both files. Existing `sonic2-campaign.sav`
files from the first version continue to load and save in place.

It does not patch the ROM or occupy emulated cartridge memory. Loading checks
the file version, game identity, checksum, stage range and Emerald values
before restoring known game fields. Invalid saves are preserved, and a valid
backup can be opened read-only. Disabling the mod keeps your files. Campaign
saves are local-only and cannot be combined with netplay. Compatible quickstates
include the active campaign session, as described above.

## Shadow the Hedgehog (experimental)

Shadow now uses **Sonic Megamix v3** graphics, directional animations, water
and Super palettes, and source-derived abilities. The sprite-sheet prototype
has been retired. In **Mods -> Megamix Characters**, select the same verified
owner ROM used for Mighty, enable **Shadow (Experimental)**, and choose
**SHADOW EXP** in title **OPTIONS**. No donor artwork or ROM ships in releases.

- **B/C:** jump, then press again for a double jump or homing attack when an
  eligible enemy or monitor is nearby in front.
- **A on ground:** boost for five rings. Hold A during a homing attack to chain
  targets; each additional target costs five rings and requires more than five.
- **A in free fall:** curl into a ball.
- **B+C together in air:** transform/revert with seven Emeralds and 50 rings.
- **Super, A on ground:** Chaos Control; hold A to maintain speed, tap for more
  acceleration. Rings drain faster. Release A to cancel.
- **Super, A in air with an active invincibility-monitor reward:** Chaos Blast.

Default keyboard: **X/C = B/C**, **Z = A**. Terrain, enemies, checkpoints,
death and stage transitions remain native Sonic 2. HUD/lives and special-stage
art remain stock. This is an experimental behavior port, with full campaign
and online qualification still outstanding. Graphics, animations and original
mechanics: **Team Megamix**; characters: **SEGA / Sonic Team**.
[Credits](game/assets/megamix/CREDITS.txt) and
[source bindings/validation](docs/SONIC2_MEGAMIX_CHARACTERS.md).

## Six-player campaign party

Title **OPTIONS** supports up to six party slots. All six characters can travel
together with independent AI companions. Players 1 and 2 stay distinct; later
slots may repeat characters. Up to six human players are supported locally
and in online rooms. Unoccupied local slots use AI companions. Native VS
remains two competitors.

For local split-screen, enable **Local Split-Screen** in the launcher's **Mods**
page and assign each player's input device in **Controls**. Select the characters
in the title's **OPTIONS** menu, then start **1 PLAYER**. Each occupied local slot
gets its own camera. Two players sit side by side, three or four use a 2×2 grid,
and five or six use a 3×2 grid. CPU companions share the party without taking
a screen. The campaign still shares rings, checkpoints and stage progression.
Menus and Special Stages use one view. Native **2 PLAYER** Competition keeps its
original format.

## Mighty the Armadillo (experimental spike)

Mighty is the sixth character option. In **Mods**, select your raw **Sonic
Megamix v3** ROM and enable **Mighty (Experimental)**, then choose **MIGHTY**
in the title's **OPTIONS** roster. The exact donor is 1,283,224 bytes with
SHA-256 `85d9e9ba79f0035d5854618666ff198871abe1931558496e6563b1cd90e5cdbe`.
For a ZIP donor, `py tools/import_sonic2_mighty.py <donor.zip> --runtime <game-folder>`
privately stages the verified ROM. Donor artwork is not bundled in releases.

This Sonic 2 spike uses native Sonic physics and timing, with mappings,
DPLCs and palettes from the same verified Megamix v3 source as Sonic 3's
Mighty import. Some unusual poses use nearby source artwork. The Megamix
shield inventory and elemental abilities are not yet ported to Sonic 2.
Graphics credit: **Team Megamix**; characters: **SEGA / Sonic Team**.

## Player 1 Super forms

Sonic, Tails, Amy, Knuckles, Shadow and Mighty can go Super as Player 1. Collect all seven Chaos
Emeralds and at least 50 rings, then hold jump through the apex (Shadow uses B+C in air). Each character
keeps their own sprites and abilities, with native Super speed, invincibility,
ring drain and reversion. Knuckles still requires the enabled S3&K donor mod;
Amy uses the existing Amy donor. Companions and native VS do not gain Super.
Special stages always use stock Sonic and Tails. Death pits, crushing and
drowning remain dangerous; this does not add Hyper forms or Super Flickies.

Source and validation: [Player 1 Super forms](docs/SONIC2_PARTY_SUPER.md).

## Optional high refresh rate and practice settings

In **Mods -> Presentation -> High refresh rate**, choose **120 Hz**, **144 Hz**
or **Display refresh**. This is off by default. Camera and actors interpolate
between normal game ticks, adding one tick of visual latency. Game speed,
controls, audio and widescreen object activation keep their original cadence.
The setting also works with widescreen disabled.

Interpolation currently supports regular Sonic/Tails play with up to two party
slots. Donor characters, larger parties, transitions, menus, special stages and
native split-screen retain ordinary completed images. Changing scenes, loading
a state or changing the output size discards incompatible presentation history.

Under **Mods -> Practice**, **Infinite lives**, **Infinite time** and **Easy Debug Mode** are separate,
off by default settings. Lives remain after death/retry; the stage timer stops
at 9:59. Drowning, death animations and competition round countdowns retain
their normal rules. These settings persist without changing campaign SRAM.
Easy Debug enables the original item-placement controls without entering a
sound-test code: B enters or leaves placement, A changes the item and C places it.

A Knuckles-led campaign requires the original combined **Sonic & Knuckles +
Sonic 2** image in the Knuckles feature's **Knuckles in Sonic 2 ROM** resource.
Player 1 then selects the original KiS2 object placements automatically. Terrain,
rings and collision remain the shared Sonic 2 data. Other leads and competition
keep their normal stages; a Knuckles companion can use the S3&K donor alone.

## Experimental widescreen mod

In the launcher's **Mods** page, enable **Widescreen** and choose **Adaptive
(fit window)**, **16:9**, **21:9**, or **32:9**. The same controls are available
in the in-game settings overlay. Fresh profiles default to adaptive Fit to
screen. Existing saved aspect and enable choices persist between launches.

This uses a Sonic-2-specific custom renderer through the shared framework's
Sonic 1 mod interface. It reconstructs scenery from the real stage data,
expands object spawning/culling and ring visibility, anchors the gameplay HUD
to the screen, and keeps the selected canvas through title cards and fades.
Adaptive follows live window resizing without a 32:9 cap; the practical
limits are texture size, memory, and rendering cost.

While enabled, the mod also gives level simulation extra CPU
headroom so the wider active object range does not inherit the original
hardware's slowdown. Physics still advances once per VBlank; music, DMA,
interrupts and display timing retain their normal clocks. Disabling the mod
restores native CPU timing.

For development, `--widescreen fit`, `--widescreen 32:9`, and
`--widescreen off` override the saved selection. `--widescreen stage` requests
the entire stage width; arbitrary ratios such as `--widescreen 64:9` also work.

First-pass limitations:

- Special-stage scenery expands, but the half-pipe and its HUD retain the
  original centered projection.
- Native two-player competition keeps its split-screen format with both views
  extended, independent cameras and roster-aware HUDs. The original race rules
  and results remain in use.
- Extreme stage-length views can exhaust the original dynamic-object pool.
  Loading prioritizes objects nearest the players; rendering itself has no
  Genesis sprite-per-line limit.
- This is an experimental port, not a full-game/boss-route certification.
  Collision and stage decompression are unchanged, but expanded activation
  deliberately changes when off-screen enemies and objects begin updating.

Renderer details and input-only validation commands are in
[CUSTOM-VIDEO.md](game/CUSTOM-VIDEO.md).

## Netplay development

The native target opts into the shared `segagenesisrecomp` delay-sync runtime
and the `recomp-ui` lobby flow. Build the `SonicTheHedgehog2Recomp` target,
then launch two local peers with:

```powershell
.\scripts\launch_netplay_pair.ps1
```

The host controls Sonic/player 1 and the guest controls Tails/player 2 using
each process's player-1 device bindings. Use
`-Headless -Scenario Campaign -Frames 1200` for the primary Sonic & Tails
synchronization test, or `-Scenario Versus` for the native split-screen gate.
Hosted lobbies, LAN rooms, direct connections, and ICE use the same runtime
frame-admission path.

During Sonic 2's native split-screen mode, each peer gets a full-window local
view: the host/slot 0 sees the top (Sonic) viewport and the guest/slot 1 sees
the bottom (Tails) viewport. The crop is presentation-only; deterministic
framebuffer hashes and emulated state still contain the complete split frame.

Static recompilation port of Sonic the Hedgehog 2 (Genesis, 1992)
to native C, sharing the recompiler / runner engine with
[SonicTheHedgehogRecomp](https://github.com/mstan/SonicTheHedgehogRecomp).
The native build is a clean-room implementation (own VDP / bus / Z80
scheduling, ymfm FM, permissively-licensed throughout); the AGPL
clownmdemu core is a development-only conformance oracle and is never
part of the shipped binary.

## Status

Sonic 2 boots through the SEGA logo, reaches the title screen, and
enters the attract demo.

**Two-player versus mode works natively.** Sonic 2's split-screen runs
the VDP in interlace mode 2 (double vertical resolution: 448 lines,
8×16-pixel cells for planes and sprites, double-res sprite coordinates
and vertical scroll). This is a consumed feature of the shared
`segagenesisrecomp` engine: its clean-room VDP renders the full
448-line interlaced frame progressively — every line is a real
rendered line, both fields, no squish hack.

Two presentation modes (engine feature, both correct):

- `interlace_display=tv` (default) — squashes 448→224 exactly like the
  original hardware looked on a TV; each player viewport appears
  vertically compressed, as on a real Genesis.
- `interlace_display=raw` — presents all 448 lines at full height: the
  window extends vertically and both player viewports display in
  proper 4:3 at full vertical detail. Sharper than original hardware
  could show; kept because we can.

Set the mode either via the CLI:

```cmd
SonicTheHedgehog2Recomp.exe --interlace-display=raw
```

or by adding a line to `debug.ini` next to the .exe:

```ini
interlace_display=raw
```

1P gameplay is unaffected (non-interlaced rendering is unchanged).

## Known behavioral differences (not defects)

- **Special stages run ~2× faster than original hardware.** The Sonic 2
  half-pipe special stage was CPU-heavy enough to lag the original 68000,
  so its main loop effectively ran at ~30 Hz. The recomp executes the same
  code as native, never overruns the frame budget, and runs it at a full
  60 Hz — technically *more* faithful to the code's intent, but it changes
  the tuned feel. This is a hardware-timing-fidelity gap (a future
  frame-lag-emulation enhancement), **not** a correctness bug. See
  [`ISSUES.md`](ISSUES.md) (ENH-1) for the measurements and analysis.

## Layout

This repo owns Sonic 2's implementation: characters/AI, campaign and quickstate
adapters, menu/image decoders, ROM configuration, disassembly, annotations and
game tests. Only reusable framework code comes from the pinned
[segagenesisrecomp](https://github.com/RetroPortingToolKit/segagenesisrecomp) submodule:

```
SonicTheHedgehog2Recomp/                ← this repo
├── CMakeLists.txt                      ← one call to the shared title function
├── title.json                          ← Sonic 2 sources, features and resources
├── game/                               ← Sonic 2 source + game.toml + annotations
│   └── s2disasm/                        ← pinned source disassembly submodule
├── tests/, tools/, docs/                ← game-owned validation and documentation
└── segagenesisrecomp/                  ← submodule (shared engine)
    ├── runner/                         ← shared runtime and opt-in interfaces
    └── recompiler/                     ← shared compiler, no Sonic 2 implementation
```

Generated C is ignored build output under `build/generated/sonic2/`, not a
source-tree input.

CMake resolves the engine through the committed `segagenesisrecomp` submodule.
The shared build command accepts an explicit `--engine` development checkout;
releases use the committed engine and UI pins.

## Build

> **Prebuilt binaries are on the
> [Releases](https://github.com/mstan/SonicTheHedgehog2Recomp/releases) page —
> supply your own ROM.** You can also build from source below.

The engine is a git submodule, so a recursive clone is self-contained:

```bash
git clone --recursive https://github.com/mstan/SonicTheHedgehog2Recomp.git
cd SonicTheHedgehog2Recomp
# (cloned without --recursive? run: git submodule update --init --recursive)
```

ROMs and generated C are not bundled; the runtime uses the clean-room backend.

Install CMake 3.24+, Python 3.11+, Git, Ninja, stable Rust with Cargo, and a C/C++ toolchain.
For MinGW, install the `x86_64-pc-windows-gnu` Rust target. Windows
uses MinGW GCC/G++ and SDL2 from the same installation. Linux uses Clang or GCC,
SDL2 and OpenGL development packages; macOS uses Apple Clang and SDL2.

From the title checkout, pass the original supported Sonic 2 ROM directly:

```sh
python segagenesisrecomp/tools/build_title.py --title . --rom "/path/to/original/sonic2.bin" --build-dir ../build/sonic2
```

The target and ROM prefix come from `title.json`. Generated code stays in the
build directory; the ROM remains unchanged. Open
`../build/sonic2/bin/SonicTheHedgehog2Recomp` (`.exe` on Windows), select your
ROM, and use **PLAY**. Repeat the same command for incremental builds.
The quick profile, native execution and counted interpreter fallbacks are the defaults.

### Optimized release packages

Build from clean default-branch source with its committed dependencies. Use the
engine's release profile; `CMAKE_BUILD_TYPE=Release` alone is insufficient.

```sh
python segagenesisrecomp/tools/build_title.py --title . --rom "/path/to/original/sonic2.bin" --build-dir ../build/sonic2-release --profile release
python segagenesisrecomp/tools/package_title.py --title title.json --build-dir ../build/sonic2-release --platform windows --output ../packages/SonicTheHedgehog2Recomp-windows-x64.zip
```

Run Linux packaging on a Linux build host with `--platform linux --format appimage`
and an `.AppImage` output name. Packaging refuses quick and LLE trees and never
includes the ROM. It builds the declared native sound importer from source;
players do not need Python. Build hosts install the engine's
[release requirements](https://github.com/RetroPortingToolKit/segagenesisrecomp/blob/master/tools/release/requirements.txt); `--tools-python /path/to/build-python` selects
an interpreter containing those dependencies.

Custom VGM playback uses a replaceable Game_Music_Emu library. Release source
must pin the owned fork revision that routes PCM/DAC writes through Nuked
YM2612 channel 6, including its enable, stereo and mute controls. A local source
override is for development qualification. See the shared
[build and packaging guide](https://github.com/RetroPortingToolKit/segagenesisrecomp/blob/master/docs/BUILDING.md).

## Audio & video enhancements (opt-in)

The runner includes an optional **verified-enhancement shadow** layer — QoL
audio/video improvements that run alongside the authentic hardware emulation and
substitute only after continuously proving they still match it (reverting loudly
if they ever stop). **Off by default** (output is byte-identical to raw hardware
emulation); enable per-run via environment variables:

| Variable | Values | Effect |
|----------|--------|--------|
| `GENESIS_SCREEN` | `raw` (default), `crt`, `trinitron`, `composite`, `linear` | Present-time color model — maps the Genesis 9-bit gamut through a CRT/phosphor model (gamma + lifted black). `raw` is bit-identical passthrough. |
| `GENESIS_AUDIO_SHADOW` | `0` (default) / `1` | Arms the YM2612 FM shadow — a parallel `ymfm` chip with a relaxed output low-pass that keeps the cleaner, less-aliased highs. |
| `GENESIS_FM_LADDER` | unset (default) / `off` | With `off`, renders the FM shadow through ymfm's ladder-free `ym3438` (no YM2612 DAC crossover crunch). Needs `GENESIS_AUDIO_SHADOW=1`. |

```bash
GENESIS_AUDIO_SHADOW=1 GENESIS_FM_LADDER=off GENESIS_SCREEN=crt ./SonicTheHedgehog2Recomp sonic2.bin
```

Full design, verifier algorithm, and rationale: `segagenesisrecomp/docs/SHADOW_ENHANCEMENTS.md`.

## Regenerate

The shared build command regenerates code when its ROM, source configuration or
recompiler changes. For generation alone in an already configured tree:

```sh
cmake --build ../build/sonic2 --target genesisrecomp_generate_sonic2 --parallel 3
```

The engine's quick profile includes diagnostics. Release-profile builds remove
the developer instrumentation.

## Recent regen stats

This is an earlier generation record; current counts depend on the source and ROM.

```
[GenesisRecomp] Game config: 384 jump tables, 5023 extra funcs
[FunctionFinder] 4027 functions found
[FunctionFinder] Jump-table discovery: pc_indexed=349 manual=331 unresolved=22
[Codegen] Final function count after boundary splitting: 4425
```

That run left 22 unresolved PC-indexed dispatches, recording the extractor's
coverage at that revision.

## Contributors


## Credits and license

For this project's code covered by the [PolyForm Noncommercial License](LICENSE),
[PERMISSIONS.md](PERMISSIONS.md) grants standing permission for voluntary
donations, sponsorships, and advertising revenue, including support for broader
development initiatives. Payment must not buy access to the software, games
built with it, or their updates, features, or game content, including early access.

Matthew Stanley has authority from the relevant copyright holders to grant
these permissions for the project's PolyForm-covered code. Third-party
components and code explicitly licensed under other terms retain those terms.

The optional audio driver uses Clone Driver v2 by Clownacy, with
the [implementation by TheBlad768](https://github.com/TheBlad768/s1disasm-clone-driver)
and Mega PCM 2.1 by Vladikcomper. The driver and PCM license notices
accompany the compiled release packages.

Releases ship with permissive
third-party components (ymfm BSD-3, superzazu z80 MIT, clowncommon
ISC, SDL2 zlib) — see `segagenesisrecomp/LICENSING.md` and
`THIRD-PARTY-LICENSES.md`. The AGPL clownmdemu core is used only by
unshipped development/oracle builds. The Sonic the Hedgehog 2 ROM
itself is **not provided** and must be obtained legally.

---

<p align="center">
  <sub><b>R.A.I.D. — Retro AI Development</b> · a Discord for AI-assisted retro reverse-engineering, decomp &amp; recomp</sub>
</p>

<p align="center">
  <a href="https://discord.gg/Ad9BwSzctP"><img src=".github/raid-discord.png" alt="Join the Retro AI Development (R.A.I.D.) Discord" width="200"></a>
</p>

## QA

[TheGabeMaster29](https://github.com/TheGabeMaster29) — QA testing.
