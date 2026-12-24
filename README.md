# F-Zero GX

[![Build Status]][actions] [![Code Progress]][progress] [![Fuzzy Match]][progress] [![DOL Progress]][progress] [![RELs Progress]][progress] [![Data Progress]][progress] [![Discord Badge]][discord]

[Build Status]: https://github.com/karamzov123/fzero-gx-decomp/actions/workflows/build.yml/badge.svg
[actions]: https://github.com/karamzov123/fzero-gx-decomp/actions/workflows/build.yml
[Code Progress]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=code&label=Code&category=all
[Fuzzy Match]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=fuzzy_match&label=Fuzzy&category=all
[DOL Progress]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=code&label=DOL&category=dol
[RELs Progress]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=code&label=RELs&category=modules
[Data Progress]: https://decomp.dev/karamzov123/fzero-gx-decomp.svg?mode=shield&measure=data&label=Data
[progress]: https://decomp.dev/karamzov123/fzero-gx-decomp
[Discord Badge]: https://img.shields.io/discord/727908905392275526?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[discord]: https://discord.gg/hKx3FJJgrV

[<img src="https://decomp.dev/karamzov123/fzero-gx-decomp.svg?w=1024&h=320" width="1024" height="320" alt="Live progress treemap">][progress]

A matching decompilation of **F-Zero GX** (2003) for the Nintendo GameCube.

**Goal:** source from which anyone could create a *recompilation* of F-Zero GX for any platform,
the way a third-party PC port followed the Super Smash Bros. Melee decompilation, while the same
tree keeps rebuilding all 16 retail executables byte for byte with the original Metrowerks
CodeWarrior toolchain. This project does not write a port; it makes one possible. The byte match
is the proof of correctness. The source must also be faithful: one file per original translation
unit, typed data, natural C where the original used C, original assembly only where evidenced, a
clean boundary between game code and the GameCube SDK/hardware, and no compiler-steering tricks.
The full scope, requirements and measured baseline are in
[docs/RECOMPILATION_SCOPE.md](docs/RECOMPILATION_SCOPE.md).

> [!IMPORTANT]
> This repository does **not** contain any copyrighted game assets, binary dumps, or ROM files. A legally obtained copy of the retail game is required to extract the original targets and build the project.

---

## Current State

**Recompilable reconstruction complete** — measured on **2026-12-23** (USA `GFZE01`; objdiff report,
[`tools/scope_metrics.py`](tools/scope_metrics.py), and [`tools/consolidate/hostlink.py`](tools/consolidate/hostlink.py)):

| Measure | Value |
|---|---|
| Executables | **16 / 16** rebuild byte for byte (`16 files OK`) across USA `GFZE01`, PAL `GFZP01`, and NTSC-J `GFZJ01` |
| Functions (objdiff) | **7,351 / 7,351** match (`100.0%` of code bytes; `7,421 / 7,421` PAL, `7,376 / 7,376` JPN) |
| Translation units (R1) | **DONE** — DOL: `276 / 276` mapped TUs build as one unit; RELs: `212 / 212` TU files build as one unit (`495` code units in the link, `3` standalone assembly) |
| Data ownership (R2) | **DONE** — all data is typed C in its owning file; `8` hand-owned typed data-only TUs ([docs/BACKLOG.md](docs/BACKLOG.md)), `0` layout scaffolding names, `0` padded-table blobs |
| Build independence (R3) | **DONE** — `0` literal-pool primers, `0` pool-remapped units, `0` `noprologue` blocks |
| Platform boundary (R4) | **DONE** — `0` hardware-address literals and `0` intrinsic calls in REL source; **506 / 506** C files (DOL, SDK, middleware, and all 15 RELs) compile cleanly under 64-bit host GCC `-std=c11` and **16 / 16** modules link with `0` duplicate definitions |
| Portable C (R5) | **DONE** — `0` `addr_to_int`, `0` `unk_views`, `0` `ptr_to_int`, `0` `decl_census` conflicts, `0` active `views_census` clusters, `0` lost call arguments (`callargs.py`), `0` real partial struct views (`views64.py`), `0` real object-size literals (`sizes64.py`) |
| Compiler-diff devices (R6) | **10** marked (all at measured MWCC compiler floors; [docs/BACKLOG.md](docs/BACKLOG.md), [docs/CRI_COMPILER.md](docs/CRI_COMPILER.md)), `2` compiler stand-ins, `12` CRI compiler behaviour notes, `14` pragma setters; `45` stripped-function stand-ins counted apart ([docs/LOST_CODE.md](docs/LOST_CODE.md)) |
| Naming & interfaces (R7) | **DONE** — **0 / 7,384** functions still named `fn_`; every function, global, member, argument, and local has a readable name |
| Lint | **0** findings |

### Progress from baseline to completion

Measured with the same definitions (`tools/scope_metrics.py --rev`):

| Measure | 2026-11-20 (`2d61b75e9`) | 2026-12-19 (`c699a686e`) | 2026-12-23 |
|---|---:|---:|---:|
| Code units in the link | 3,032 | 493 | 495 |
| REL TU files built from several units | 56 | 0 | 0 |
| DOL TUs built as one unit | 0 / 274 | 274 / 274 | 276 / 276 |
| Data units (2026-12-23: all typed data-only TUs) | 4,565 | 8 | 8 |
| Literal-pool primers / remapped units | 459 / 1,214 | 0 / 0 | 0 / 0 |
| Layout scaffolding names | 8,684 | 0 | 0 |
| Compiler-diff devices | 95 | 46 | 10 |
| Optimizer-pragma setters | 821 | 17 | 14 |
| Byte-offset views (REL) | 2,719 | 295 | 16 (0 active) |
| Pointer-to-integer / `unk_` views (REL) | 632 / 451 | 90 / 24 | 0 / 0 |
| Functions named `fn_` | 6,440 | 0 | 0 |

## Downstream Recompilation & Porting

All seven requirements of [docs/RECOMPILATION_SCOPE.md](docs/RECOMPILATION_SCOPE.md) (R1–R7) are met:
the entire USA tree compiles and links on a 64-bit host while continuing to rebuild all 16 retail
executables byte for byte across USA, PAL, and Japan.

To build a downstream port or recompilation from this source tree:

1. **Supply the platform layer** documented in [docs/PLATFORM_BOUNDARY.md](docs/PLATFORM_BOUNDARY.md)
   — the 58 symbols not defined by C files on a host (GX FIFO command stream, OS/DVD/CARD/PAD/VI/AI/AX
   SDK replacements, low-memory globals, linker arena, `password_get_console_hash`, and `libm`).
2. **Swap loaded assets in the asset loader** (models, course collision, motions, archives, bitmaps,
   sound banks) — byte-stream decoders (MPEG, ADX, WAV, SFD, sound sequences, Shift-JIS) already use
   explicit big-endian helpers in `include/byte_order.h`.
3. **Guard the 8 retail game faults** catalogued in [docs/PLATFORM_BOUNDARY.md](docs/PLATFORM_BOUNDARY.md)
   (uninitialized locals, NULL dereferences, and divide-by-zero that the GameCube survives but a host
   may trap on).
4. **Verify host portability** after any source edit:
   ```sh
   python3 tools/consolidate/hostlink.py --types --undefined
   python3 tools/consolidate/callargs.py
   python3 tools/consolidate/views64.py
   python3 tools/consolidate/sizes64.py
   ```

Pull requests (such as naming refinements, further compiler-floor research, or portability fixes
discovered while running a host build) are welcome; every change must keep the 16-target hash check,
`fzgx lint`, and all three region builds green.

F-Zero AX (arcade, `GFZJ8P`) was used only as evidence for TU boundaries and names; none of its
bytes or code are committed.

### Supported Versions

| Game ID | Region | Revision | Status |
|---|---|---|---|
| `GFZE01` | North America (NTSC-U) | Rev 0 | **Primary target** (all 16 targets verified) |
| `GFZP01` | Europe (PAL) | Rev 0 | Builds byte for byte |
| `GFZJ01` | Japan (NTSC-J) | Rev 0 | Builds byte for byte |

---

## What Is Being Matched

The retail disc contains **16 distinct PowerPC executables**. Every single one of them is built and byte-verified by the build system:

| Target | Description | Size / Scope |
|---|---|---|
| `sys/main.dol` | Main game executable and engine core: Dolphin SDK, MetroTRK debugger, MSL runtime, CRI ADX audio, AXFX sound engine. | ~2.9 MB |
| `main.rel` | In-race gameplay engine: vehicle physics, camera, track collision, AI, machine customization, rendering. Reconstructed from `files/enemy_line/line__.bin` (encrypted and LZ-compressed on disc). | ~2.3 MB |
| `files/fze.*.rel` (14) | Relocatable game modules: title, pilotpoint, customisation, story, replay, memory card, sound, movie player, options, and menu screens. | ~1.8 MB total |
| `files/fze.sample.rel` | Bootstrap loader that locates, decrypts, and dynamically links `main.rel` into memory at runtime. | ~16 KB |

The build finishes with `16 files OK` when all targets match their respective retail SHA-1 checksums.

---

## Repository Structure

- `config/` dtk configuration, symbols and splits per region
- `src/` reconstructed source (`dol/`, `rel/<module>/`), one file per translation unit
- `include/` headers (SDK, middleware, recovered layouts)
- `docs/` scope, policies and compiler findings
- `tools/` build and decompilation tooling (`fzgx.py` CLI)
- `orig/` retail binaries (gitignored, user-supplied)

---

## Prerequisites & Dependencies

The build system utilizes [decomp-toolkit (dtk)](https://github.com/encounter/decomp-toolkit), [ninja](https://ninja-build.org/), and [wibo](https://github.com/decompals/wibo) (a lightweight 32-bit Windows binary wrapper that runs original Metrowerks CodeWarrior compilers natively on Linux and macOS without a full Wine install).

Original compilers are automatically downloaded during the initial project configuration.

### Linux

Install Python 3.10+, Ninja, and `uv`:

```sh
# Debian / Ubuntu
sudo apt update && sudo apt install -y build-essential git python3 python3-pip ninja-build

# Arch Linux
sudo pacman -S --needed base-devel git python ninja

# Install uv (fast Python package and project manager)
curl -LsSf https://astral.sh/uv/install.sh | sh
```

### macOS

Install dependencies using [Homebrew](https://brew.sh/):

```sh
brew install git ninja python
curl -LsSf https://astral.sh/uv/install.sh | sh
```

*(Note: On Apple Silicon, `wibo` runs under Rosetta 2 seamlessly.)*

### Windows

Native Windows tooling is strongly recommended (WSL is **not** required and is discouraged for diffing due to filesystem notification limits):

1. Install [Python](https://www.python.org/downloads/) and ensure **"Add Python to PATH"** is checked.
2. Install [ninja](https://github.com/ninja-build/ninja/releases) and add it to your `%PATH%` (or run `pip install ninja`).
3. Install [uv](https://docs.astral.sh/uv/):
   ```powershell
   powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"
   ```

---

## Building

### 1. Clone the repository

```sh
git clone https://github.com/karamzov123/fzero-gx-decomp.git
cd fzero-gx-decomp
```

### 2. Prepare the original game assets

Place a legally acquired retail disc image of F-Zero GX (USA / `GFZE01`) in the `orig/` directory (supported formats: `.iso`, `.gcm`, `.rvz`, `.wia`, `.wbfs`, `.ciso`, `.tgc`).

Extract the retail executables and decrypt `line__.bin`:

```sh
uv run tools/prepare_orig.py --version GFZE01
```

This step populates `orig/GFZE01/` with the original binaries and displays their SHA-1 hashes. The disc image may be safely deleted or moved afterwards.

### 3. Configure the build

```sh
python configure.py
```

To configure for another revision (when supported), specify `--version <GAME_ID>`.

### 4. Build and verify

```sh
ninja
```

When the build succeeds, `ninja` links all 16 executables and checks their SHA-1 checksums:

```
[182/185] CHECK config/GFZE01/build.sha1
16 files OK
```

### 5. Enable the lint hook (contributors)

```sh
git config core.hooksPath tools/hooks
```

Every commit then runs `uv run tools/fzgx.py lint`, the same check CI runs on every push and pull request.

---

## Matching & Interactive Diffing

### Using `objdiff` (GUI)

[objdiff](https://github.com/encounter/objdiff) provides live, interactive side-by-side assembly diffing against retail code.

1. Download the latest release of `objdiff` for your OS.
2. Under **Project Settings**, set the **Project Directory** to the root of this repository.
3. The configuration will load automatically from `objdiff.json`.
4. Select any function from the left sidebar. Any changes saved to source files or headers will automatically trigger a background rebuild and refresh the diff view.

### Using the `fzgx` CLI

The repository includes a unified decompilation assistant CLI at `tools/fzgx.py`:

```sh
# View overall honest authored code progress
uv run tools/fzgx.py honest

# Recompilation-scope counters per module (data units, pool maps, primers, noprologue, devices)
uv run tools/fzgx.py scope --list

# Retail disassembly of one function from the active split (module:name for REL-local names)
uv run tools/fzgx.py asm fn_12_33604

# Find unmatched functions under a specific size
uv run tools/fzgx.py inventory --module main_rel --status unmatched --max-size 256

# Claim a function and export its initial C context and assembly diff
uv run tools/fzgx.py claim fn_1_XXXX --agent <your_name>

# Check your C implementation against retail object code
uv run tools/fzgx.py check fn_1_XXXX

# Test against all supported Metrowerks CodeWarrior versions
uv run tools/fzgx.py check fn_1_XXXX --versions all

# Run the strict project linter (checks for hardcoded addresses, invalid constructs)
uv run tools/fzgx.py lint

# Submit a matched function and verify all 16 targets link
uv run tools/fzgx.py submit fn_1_XXXX --agent <your_name> --message "matched function description"
uv run tools/fzgx.py verify
```

---

## Contributing

We welcome contributions from everyone! Whether you are an experienced decompiler or matching your very first function:

- Review [CONTRIBUTING.md](CONTRIBUTING.md) for full pull request and workflow guidelines.
- Review [docs/CODING_RULES.md](docs/CODING_RULES.md) for code structure standards (no hardcoded pointer literals, shiftability requirements, proper struct typing).
- Follow [the reconstruction standards and pinned community survey](docs/RECONSTRUCTION_STANDARDS.md) and [assembly policy](docs/ASM_POLICY.md). Prefer the evidenced original language and translation unit—not universal `.s` splitting or header-only assembly. OS.c is one mixed C/CodeWarrior-assembly unit, with individual body approvals rather than a file-wide lint exemption.
- Consult [docs/MWCC_IDIOMS.md](docs/MWCC_IDIOMS.md) for patterns and CodeWarrior compiler quirks discovered across the project.
- Join the discussion on the [GameCube / Wii Decompilation Discord][discord] in `#dtk`.

---

## Credits & Acknowledgements

This project is built on the shoulders of the GameCube/Wii decompilation and modding communities:

- [decomp-toolkit](https://github.com/encounter/decomp-toolkit), [objdiff](https://github.com/encounter/objdiff), [wibo](https://github.com/decompals/wibo), and [dtk-template](https://github.com/encounter/dtk-template) by **encounter** and the **decompals** community.
- **CosmoCortney** for [Line__Crypt](https://github.com/CosmoCortney/Line__Crypt) and **bobjrsenior** for [SMB_LZ_Tool](https://github.com/bobjrsenior/SMB_LZ_Tool), which made decrypting and decompressing `line__.bin` (`main.rel`) possible.
- The **F-Zero GX modding community** for over a decade of reverse-engineering track, model, and engine formats.
- All past and present contributors to this repository and its forks.

---

## License

The source code and tooling created in this repository are dedicated to the public domain under the [Creative Commons Zero 1.0 Universal (CC0 1.0)](LICENSE) license.

*F-Zero GX is a trademark of Nintendo. Game content, assets, and original binaries are © 2003 Nintendo / Sega / Amusement Vision. This project is an independent educational and preservation effort and is not affiliated with or endorsed by Nintendo or Sega.*
