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

Measured on **2026-12-19** at `c699a686e` (USA `GFZE01`; objdiff report and
[`tools/scope_metrics.py`](tools/scope_metrics.py), which can measure any revision with `--rev`):

| Measure | Value |
|---|---|
| Executables | **16 / 16** rebuild byte for byte (`16 files OK`); PAL `GFZP01` and NTSC-J `GFZJ01` also build byte for byte |
| Functions (objdiff) | 7,351 / 7,351 match; 100% of code bytes (2,937,044) and 100% of data bytes (5,068,413) |
| Translation units (R1) | DOL: 274 mapped TUs, all build as one unit. RELs: 212 TU files, all build as one unit. 493 code units in the link (3 of them assembly) |
| Build independence (R3) | 0 literal-pool primers, 0 pool-remapped units, 0 `noprologue` blocks, 0 layout scaffolding names |
| Data ownership (R2) | All data is typed C in its owning file; 8 of the files are data-only TUs (tables with no code), listed in [docs/BACKLOG.md](docs/BACKLOG.md) |
| Assembly | 3 standalone assembly units; the CodeWarrior `asm` functions are reviewed in `config/original_assembly.json` |
| Compiler-diff devices (R6) | **46** marked, in 22 files (15 in `adx_dcd5.c`); 17 optimizer-pragma setters remain in source |
| Stripped-function stand-ins | 39, counted apart from devices ([docs/LOST_CODE.md](docs/LOST_CODE.md)) |
| Platform boundary (R4, REL source) | 0 hardware-address literals, 0 intrinsic calls |
| Portable C (R5, REL source) | 295 byte-offset views, 136 pointer-to-integer casts, 24 `unk_` field views, 9 address-to-integer casts (review queues: some are legitimate byte streams) |
| Naming (R7) | 4,977 of 7,384 functions still named `fn_` |
| Lint | 0 findings |

The binary is finished. The source is not yet complete: matching bytes does not prove the C is
natural, device-free or portable.

### Progress over the last week

Same definitions at both points (`tools/scope_metrics.py --rev`):

| Measure | 2026-12-12 (`65938e9b9`) | 2026-12-19 (`c699a686e`) |
|---|---:|---:|
| Code units in the link | 559 | 493 |
| REL TU files built from several units | 2 | 0 |
| DOL TUs built as one unit | 266 / 270 | 274 / 274 |
| Data units (2026-12-19: all typed data-only TUs) | 107 | 8 |
| Compiler-diff devices | 312 | 46 (+39 reclassified as stand-ins) |
| Optimizer-pragma setters | 202 | 17 |
| Byte-offset views (REL) | 3,183 | 307 |
| Pointer-to-integer casts (REL) | 174 | 138 |
| Functions named `fn_` | 6,306 | 4,977 |

## What Is Needed for Completion

The project is complete when every function matches, every function the original wrote in C is
natural C, assembly appears only where the original was assembly, and no compiler-diff devices
remain ([ASM_POLICY.md](docs/ASM_POLICY.md), [RECOMPILATION_SCOPE.md](docs/RECOMPILATION_SCOPE.md)).
TU fidelity (R1) and build independence (R3) are done. Remaining work:

1. **Remove the 46 compiler-diff devices** (marked `WARNING: compiler-diff device, not original
   code`). Each needs natural C that still matches, or evidence that the original had it. Without
   a device the code usually differs only in register allocation, scheduling or inlining; each
   device's comment records what has been tried. The 17 optimizer-pragma setters
   (`opt_propagation`, `opt_dead_assignments`, `opt_common_subs`, `scheduling`, ...) need the same
   evidence or removal. [docs/IROLOG.md](docs/IROLOG.md) prints the optimizer's own decisions for a
   function.
2. **Data ownership**: review the 8 data-only TUs; each is typed, and stays its own file unless
   evidence places its tables inside a code TU.
3. **Portable C** (R5): replace the remaining byte-offset views and pointer/integer casts with typed
   layouts. `tools/consolidate/views_census.py --skip state/r5_deferred.md` lists the clusters.
4. **Platform boundary** (R4): REL source has no hardware literals or intrinsics left; keep it so.
5. **Assembly**: keep assembly only where the original was assembly (evidence per function).
6. **Naming** (R7): replace the 4,977 `fn_` names with names from retail strings, asserts and the
   F-Zero AX reference build.

Pull requests are welcome; every change must keep the 16-target hash check, lint and the three
region builds green. Agents may pull and merge open PRs through those gates unless the owner says
otherwise.

F-Zero AX (arcade, `GFZJ8P`) is used only as evidence for TU boundaries and names; none of its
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
