# F-Zero GX

[![Build Status]][actions] [![Code Progress]][progress] [![ByteMatch]][bytematch] [![DOL Progress]][progress] [![RELs Progress]][progress] [![Data Progress]][progress] [![Discord Badge]][discord]

[Build Status]: https://github.com/karamzov123/fzero-gx-decomp/actions/workflows/build.yml/badge.svg
[actions]: https://github.com/karamzov123/fzero-gx-decomp/actions/workflows/build.yml
[Code Progress]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=code&label=Code&category=all
[ByteMatch]: https://bytematch.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=matched_functions&label=ByteMatch
[bytematch]: https://bytematch.dev/karamzov123/fzero-gx-decomp
[DOL Progress]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=code&label=DOL&category=dol
[RELs Progress]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=code&label=RELs&category=modules
[Data Progress]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=data&label=Data
[progress]: https://decomp.dev/karamzov123/fzero-gx-decomp
[Discord Badge]: https://discord.com/api/guilds/727908905392275526/widget.png?style=shield
[discord]: https://discord.gg/hKx3FJJgrV

[<img src="https://decomp.dev/karamzov123/fzero-gx-decomp.svg?w=1024&h=320" width="1024" height="320" alt="Live progress treemap">][progress]
<!-- If decomp.dev disappears: docs/progress.svg is a copy of this picture (2026-12-27). -->

[Play it](#built-on-this-source) · [Status](#status) · [Build it](#building) · [Write a port](#writing-a-port) · [Contribute](#contributing)

A complete matching decompilation of **F-Zero GX** (2003) for the Nintendo GameCube.

All 16 executables of the USA (`GFZE01`), European (`GFZP01`) and Japanese (`GFZJ01`) releases rebuild byte for byte from this source: 100% of the code and 100% of the data. Thank you to everyone who contributed.

The source is portable: every C file compiles and every module links on a 64-bit PC, and **the game runs from it on Windows, Linux, Android, Switch and PS3** in the [ports built on it](#built-on-this-source). This repository holds the game's source, not a port: to play, choose one of those.

New here? Read [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for how the game works and [docs/FILE_FORMATS.md](docs/FILE_FORMATS.md) for its files.

> [!IMPORTANT]
> You need your own copy of the game to build this. The repository holds no disc image, executable, model, texture, sound or movie. As in every matching decompilation, the reconstructed source includes the text and the number tables that are part of the game's program.

---

## Built on this source

| Project | Platform | State (December 2026) |
|---|---|---|
| [FZGX-Native](https://github.com/karamzov123/FZGX-Native) | Windows, Linux, Android | Prerelease, all three regions; Grand Prix, VS, Practice, Time Attack, the first Story chapter, F-Zero AX and the Garage; online VS Battle for up to four; [custom tracks and mods](https://github.com/karamzov123/FZGX-Mods) |
| [piconet-native](https://github.com/piconet-live/piconet-native) | Windows, Linux | Released; online races with rollback |
| [FZeroGX-nx](https://github.com/Thaolia/FZeroGX-nx) | Nintendo Switch | Released (v0.1.0), USA and European versions; Grand Prix, Practice and the garage run, races at 60 FPS |
| [fzgx-ps3](https://github.com/TheMrIron2/fzgx-ps3) | PlayStation 3 | Runs, up to 1080p at 60 FPS; no release yet |
| [GX Forge](https://github.com/karamzov123/GX-Forge) | Windows, Linux | Prerelease; a track editor, not a port: plan, build and race your own courses. Its knowledge of the game's formats draws on this decompilation |

Each needs your own copy of the game. States are as the projects describe them. Yours is missing? Open a pull request.

---

## Status

**Complete since [v1.0](https://github.com/karamzov123/fzero-gx-decomp/releases/tag/v1.0) (December 2026).** Work now goes into readability and into fixes that ports turn up.

| Measure | Value |
|---|---|
| **Match** | **16 / 16** executables byte-identical (`100.0%` code, `100.0%` data) across `GFZE01` (`7,351` fns), `GFZP01` (`7,421` fns), and `GFZJ01` (`7,376` fns) |
| **Whole files** | `277 / 277` DOL TUs & `212 / 212` REL TU files as single units; `8` hand-owned typed data-only TUs; `0` primers, pool maps, `noprologue` blocks, or layout scaffolding |
| **64-bit host build** | **508 / 508** C files compile and **16 / 16** modules link under 64-bit GCC `-std=c11`; `0` hardware literals, intrinsics, `addr_to_int`, `unk_views`, `ptr_to_int`, `decl_census` conflicts, `callargs` losses, or real `views64`/`sizes64` bugs |
| **Natural C and names** | `0 / 7,384` `fn_` functions remaining; `2` documented compiler workarounds (code that only steers the compiler) and `45` marked stand-ins for functions the retail link removed remain ([docs/BACKLOG.md](docs/BACKLOG.md)); the CRI libraries are built with an inferred compiler ([docs/CRI_COMPILER.md](docs/CRI_COMPILER.md)); `0` lint findings |

### Targets Verified (`16 files OK`)

- `sys/main.dol` — Engine core, Dolphin SDK, MetroTRK, MSL runtime, CRI ADX audio, AXFX (~2.9 MB)
- `main.rel` — In-race gameplay engine, physics, collision, AI, rendering (from encrypted/LZ `line__.bin`, ~2.3 MB)
- `files/fze.*.rel` (14) — Game mode modules: title, menus, customize, story, replay, movie player, options (~1.8 MB)
- `files/fze.sample.rel` — Bootstrap loader that decrypts and links `main.rel` (~16 KB)

---

## Building

### Prerequisites

Install Python 3.12+, [ninja](https://ninja-build.org/), and [uv](https://docs.astral.sh/uv/) (original CodeWarrior compilers and `dtk`/`wibo` are fetched automatically on configure):

- **Linux (Debian/Ubuntu):** `sudo apt install -y build-essential git python3 ninja-build && curl -LsSf https://astral.sh/uv/install.sh | sh`
- **macOS:** `brew install git ninja python && curl -LsSf https://astral.sh/uv/install.sh | sh`
- **Windows:** Install Python, `ninja`, and `uv` natively (WSL is not required).

### Build & Verify

```sh
# 1. Clone
git clone https://github.com/karamzov123/fzero-gx-decomp.git
cd fzero-gx-decomp

# 2. Place a legal retail disc image (.iso/.gcm/.rvz/...) in orig/ and extract
uv run tools/prepare_orig.py --version GFZE01   # or GFZP01 / GFZJ01

# 3. Configure and build (ends with "16 files OK")
python3 configure.py                            # add --version GFZP01 or GFZJ01 for other regions
ninja

# 4. Optional: enable commit lint hook & run host-portability checks
git config core.hooksPath tools/hooks
uv run tools/fzgx.py lint
python3 tools/consolidate/hostlink.py --types --undefined
```

---

## Repository Structure

- `config/` — `dtk` configuration, symbols, splits, and TU maps per region (`GFZE01`, `GFZP01`, `GFZJ01`)
- `src/` — Reconstructed C/assembly source (`dol/`, `rel/<module>/`), one file per translation unit
- `include/` — Shared headers (Dolphin SDK, middleware, recovered game types)
- `docs/` — [ARCHITECTURE.md](docs/ARCHITECTURE.md), [FILE_FORMATS.md](docs/FILE_FORMATS.md), [RECOMPILATION_SCOPE.md](docs/RECOMPILATION_SCOPE.md), [PLATFORM_BOUNDARY.md](docs/PLATFORM_BOUNDARY.md), [BACKLOG.md](docs/BACKLOG.md), [ASM_POLICY.md](docs/ASM_POLICY.md), [MWCC_IDIOMS.md](docs/MWCC_IDIOMS.md)
- `tools/` — Build, lint, and host-portability verification tooling
- `orig/` — User-supplied retail binaries (gitignored)

---

## Writing a port

1. **Supply the 57-symbol platform layer** documented in [docs/PLATFORM_BOUNDARY.md](docs/PLATFORM_BOUNDARY.md) (GX FIFO command stream, OS/DVD/CARD/PAD/VI/AI/AX SDK replacements, low-memory globals, linker arena, `password_get_console_hash`, and `libm`).
2. **Byte-swap loaded assets in the asset loader** (models, course collision, motions, archives, bitmaps, sound banks); byte-stream decoders already use `include/byte_order.h`.
3. **Read the list of the original's faults** in [docs/PLATFORM_BOUNDARY.md](docs/PLATFORM_BOUNDARY.md). The source guards the ones that crash other machines; the rest change how the game behaves, so the choice is yours.

---

## Contributing

Now that matching and recompilation readiness are complete, **pull requests are welcome** for ongoing codebase refinement:

- **1:1 header architecture:** About 1,850 `extern` declarations are left in `src/`. Those that repeat a header's prototype stay because retail's caller was compiled with another type; most of the rest are forward declarations within a file.
- **Structs, enums & readability:** Move reusable `.c`-local struct definitions into `include/`, and clean up decompiler-era control flow into idiomatic C.
- **The last compiler workarounds:** one inferred line in `enemy_ctrl_d.c` and three assignments in `cftfx.c` ([docs/ASM_POLICY.md](docs/ASM_POLICY.md) 3b) and 45 stand-ins for stripped functions ([docs/LOST_CODE.md](docs/LOST_CODE.md)) can be replaced when evidence for the original turns up.
- **Port-discovered fixes:** Upstream any 64-bit, endianness, or undefined-behavior fixes uncovered while running the game on a host.

Every PR must keep the 16-target hash check, `fzgx lint`, and all three region builds green. See [CONTRIBUTING.md](CONTRIBUTING.md), [docs/CODING_RULES.md](docs/CODING_RULES.md), and [docs/ASM_POLICY.md](docs/ASM_POLICY.md).

---

## How this was made

Much of the matching, naming and checking was done with AI coding assistants under human direction; the commit history marks those commits. What counts is what can be checked: the compiler's output is compared byte for byte with the retail game in three regions, and the source passes the same rules whoever wrote it. Inferred names, workarounds and gaps are marked as such.

---

## Credits & License

Built on [decomp-toolkit](https://github.com/encounter/decomp-toolkit), [objdiff](https://github.com/encounter/objdiff), [wibo](https://github.com/decompals/wibo), and [dtk-template](https://github.com/encounter/dtk-template) by **encounter** and **decompals**, **CosmoCortney**'s [Line__Crypt](https://github.com/CosmoCortney/Line__Crypt), **bobjrsenior**'s [SMB_LZ_Tool](https://github.com/bobjrsenior/SMB_LZ_Tool), the F-Zero GX modding community, and [everyone who contributed](https://github.com/karamzov123/fzero-gx-decomp/graphs/contributors). F-Zero AX (`GFZJ8P`) was used solely as reference evidence for TU boundaries and names; none of its bytes or code are committed.

Dedicated to the public domain under [CC0 1.0 Universal](LICENSE). *F-Zero GX is a trademark of Nintendo. Game content, assets, and original binaries are © 2003 Nintendo / Sega / Amusement Vision.*
