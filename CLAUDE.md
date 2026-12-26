# F-Zero GX decompilation: working notes

Matching decompilation of F-Zero GX for three regions: `GFZE01` (USA, primary), `GFZP01` (Europe), `GFZJ01` (Japan).
Each has 16 targets: `sys/main.dol`, fourteen shipped RELs and `main.rel`, which `tools/prepare_orig.py` derives from `enemy_line/line__.bin`.

**State (2026-12-25):** all 48 executables rebuild byte for byte, every function is built from source, every file is a whole
translation unit that owns its data, and every module links on a 64-bit host. Two marked compiler workarounds and 45 stand-ins for
lost code remain. The whole game has not been run from this source on another platform. Current numbers: `uv run tools/scope_metrics.py`.

## What "done" means

The project is complete when the source is:

1. **exact**: every target of every region is identical to retail;
2. **whole**: one unit per original file, each owning its data, with no build-only constructs;
3. **natural**: C where the original was C, assembly only where the original was assembly;
4. **honest**: every workaround, stand-in and inference is marked and counted, never reported as original code;
5. **portable**: it compiles and links for a 64-bit little-endian host, and what a port must supply is written down;
6. **readable**: names, types and constants say what things are;
7. **accounted for**: whatever cannot be recovered is listed with the evidence that was searched.

What is open, and why: `docs/BACKLOG.md`.

## Commands

```sh
python3 configure.py --version GFZE01 && ninja      # ends with "16 files OK"
build/tools/dtk shasum -c config/GFZE01/build.sha1  # independent check
uv run tools/fzgx.py lint
uv run tools/fzgx.py sync                           # once per checkout, before `fzgx honest` or `report`
uv run tools/scope_metrics.py
```

Host checks in `tools/consolidate/`: `callargs.py`, `byteoffs.py`, `bounds.py`, `hostlink.py --types --undefined`, `hostgx.py`,
`shiftable.py`, and with disc images in `orig/`, `hostrun.py` and `hostmodel.py`.

## Rules

- Keep all three regions identical. Check each change with three builds; when `ninja` fails, older outputs can still pass `shasum`, so
  look at both results.
- Correct the original's faults only under `#ifndef __MWERKS__`, `HOST_INIT` (`include/must_match.h`) or the byte-order macros
  (`include/byte_order.h`), with a comment on what the original does. Bytes do not prove host-only code: run it.
- No new compiler workaround, stand-in or `volatile` without its marker and the owner's approval (`docs/ASM_POLICY.md`).
- Assembly needs evidence that the original was assembly and an entry in `config/original_assembly.json`.
- No hardcoded addresses. Symbols are addressed by name; `_prolog` and `_epilog` exist in every module, so write `module:name`.
- Generated headers in `include/rel/<module>/` are not edited by hand: change `typedefs.json` and run `fzgx headers`.
- Six files use `__LINE__`. Moving lines there can change bytes.
- Never commit anything from `orig/` or `build/`, a compiler, or a byte of F-Zero AX.
- Never delete `build/` or `.fzgx/`. `.claude/settings.json` denies destructive commands; do not work around it.
- Source from other projects and forks: `docs/SOURCE_IMPORT_POLICY.md`. Standing decisions of the owner: `PROJECT_MEMORY.md`.
- Publishing goes through `tools/fleet_integrator.py`, never a plain push.

## Known dead ends

Do not repeat these without a new idea; the evidence is in `docs/history/` and `docs/MWCC_IDIOMS.md`.

- Another `-O` level, a compiler-flag sweep or random permutation has never produced a natural match for a hard function.
- The two workarounds in `docs/ASM_POLICY.md` 3b: about 160,000 forms were tried for `cftfx.c`.
- The 76 prototype pairs (`#ifdef __MWERKS__`) are evidence of the original headers: every cast form was tried at every call.
- `__save_fpr` and its family cannot be assembly units: the linker defines the same symbols.

## Where things are

- `docs/ARCHITECTURE.md`: how the game starts, its modules, what each file does
- `docs/PLATFORM_BOUNDARY.md`: what a port supplies, file formats, faults of the original
- `docs/MWCC_IDIOMS.md`, `docs/CRI_COMPILER.md`, `docs/IROLOG.md`: how the compilers behave
- `docs/REGIONS.md`: how one source builds three regions
- `config/<VERSION>/`: symbols, splits, hashes; `config/GFZE01/units.json` lists the units of every region
- `src/dol/`, `src/rel/<module>/`: one file per translation unit; `include/game/`: the shared game types
- `state/`: provenance of imports, the unit map and the function ledger
- `docs/history/`: logs and instructions of the matching phase, and `old_names.tsv`, which maps old symbol names to current ones

The complete tooling of the matching phase is in the tag `archive/2026-12-25-matching-tools`.
