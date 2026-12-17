# F-Zero GX (GFZE01) matching decompilation

Matching decompilation of F-Zero GX built on decomp-toolkit / dtk-template.
Targets: `sys/main.dol` plus fifteen RELs (fourteen shipped as `files/fze.*.rel`
and `main.rel`, which `tools/prepare_orig.py` derives from `enemy_line/line__.bin`).
`ninja` must always end with `16 files OK`.

## What "done" means (owner, 2026-10-04; refined 2026-11-12)

**The project is complete when every function of all 16 targets matches, every function the
original wrote in C is natural C, assembly appears only where the original was assembly, and no
compiler-diff devices remain.** That is the definition and it is not yet met. Assembly and devices
are governed by `docs/ASM_POLICY.md`: asm needs evidence the original was asm (instructions MWCC
cannot emit, `nofralloc` shape, known SDK/middleware source); whole functions are asm units, small
kernels live in `include/` headers; anything that only steers MWCC is a marked device
(`WARNING: compiler-diff device, not original code`), asm-only steering is the worst kind. Report
three metrics: matched, natural C, devices remaining. Stand-ins for functions the original linker stripped
(`LOST CODE`, docs/LOST_CODE.md) are not devices (owner, 2026-12-17; the practice of TWW, SMS, MKDD and others):
they are counted apart and replaced when evidence for the original appears.

**The active goal is a recompilable USA (GFZE01) reconstruction (owner, 2026-11-20):** source from
which anyone could create a recompilation/port of the game for any platform (as a third party
did for the Melee decomp), while the same tree keeps rebuilding all 16 retail executables byte for
byte. We do not write the port. The definition above is part of it; the scope adds TU fidelity,
typed data ownership, no build-system-only constructs, a clean platform boundary and portable game
C. See `docs/RECOMPILATION_SCOPE.md` (requirements R1-R7, measured baseline, work order). **Work
order: TU map (DOL first) -> TU collapse -> data ownership**, then platform boundary/portability,
with devices, natural C and naming continuing alongside. F-Zero AX (`GFZJ8P`, owner-supplied) is a
reference input for TU boundaries and names only (its debug `fzD.*.rel` modules pair 123 function
names with source files); never commit or copy its bytes. All 16 targets already link
byte-exactly; that milestone is not completion. The owner
gives standing authorization to commit and publish every verified progress batch without asking
again, through the approved `tools/fleet_integrator.py` publisher and its unchanged gates. Preserve dirty
user checkouts and independently read back the exact published SHA. Any agent may pull and merge open PRs unless the owner says otherwise (owner, 2026-11-27): merge each PR
as a `--no-ff` commit, pass the three-region build, `dtk shasum` and lint, then publish through the
publisher. See AGENTS.md and PROJECT_MEMORY.md for the durable delivery contract.

Two metrics, and the difference between them matters:

    `fzgx report`      objdiff's matched_functions / complete_units -- SOFT
    `fzgx honest`      matched functions that have a compiled C body -- HONEST

The soft number credits functions that were never written in C, because a function inside a
retail auto object matches by construction (docs/findings/280). Giving such a function its own
split *lowers* both counters with nothing regressing, so the soft number cannot answer "did
that change help". `fzgx honest --closure` is the authored-source steering table: per module, what
is authored and what each module still costs.

## Where to look

Read the one that matches the work before starting it:

- **Before starting work** → `tools/sync_upstream.sh`: merges upstream into `main` (including PRs
  upstream merged from rebuilt branches) and gates it; work on a stale `main` conflicts at PR time.
- **Open work and blockers** → `docs/BACKLOG.md`; counts come from `uv run tools/fzgx.py scope`.
- **Data ownership, TU collapse** → `tools/consolidate/README.md`, `docs/DATA_IMPORT.md`; batch
  history and evidence in `docs/TU_COLLAPSE.md` (search it, it is a log).
- **Matching, lifting, repair, SDK/donor reuse, fleet batches, MWCC allocator laws, measured dead
  ends** → `docs/AGENT_REFERENCE.md` (contents at its top), `docs/FLEET.md`, `docs/MWCC_IDIOMS.md`.
- **Retail disassembly of a function** → `uv run tools/fzgx.py asm SYMBOL` (active split only).
- **Donor decomp source** → `uv run tools/donors_fetch.py SDK` (`state/sdkimports/donors.json`).
- **Upstream PR branch** → `tools/pr_branch.sh BASE BRANCH COMMIT...` builds and verifies it at
  its exact head, refuses fork-only files, pushes to the fork.
- **Upstream sync** → `tools/sync_upstream.sh`. This fork restructured `CLAUDE.md`/`AGENTS.md`:
  on a conflict there keep the fork's file and port upstream's new lines (the script writes them to
  `.fzgx/sync/*.upstream.diff`) into `docs/AGENT_REFERENCE.md` or, for owner rules, `CLAUDE.md`.

## Permanent source-import policy (owner, 2026-10-26)

Do not directly harvest, cherry-pick or manually copy further work from **nkhoit**
(the owner's "nkoit"), including cached candidates, tools, data and repair recipes,
or indirect copies through another fork. Do not fetch its refs for direct imports.
The owner will still use this contributor's work **through pull requests**; that
workflow and maintaining already-accepted work remain allowed, and agents may merge its PRs
under the general PR rule above (owner, 2026-11-27). Keep existing landed work and attribution;
no rollback was requested. Independent **deltawave784** contributions remain allowed
under the normal gates. The direct-import restriction is permanent unless the owner
explicitly changes it. See `PROJECT_MEMORY.md` and `docs/SOURCE_IMPORT_POLICY.md`.
Historical fork reports in `docs/AGENT_REFERENCE.md` do not override this policy.

## Setup (once)

```sh
brew install ninja
git config core.hooksPath tools/hooks          # fzgx lint on every commit (CI runs it too)
# put the disc image in orig/ (RVZ/ISO), then:
uv run tools/prepare_orig.py --version GFZE01   # extracts targets, derives main.rel
python3 configure.py --version GFZE01 && ninja  # downloads dtk/objdiff/wibo/compilers on first run
uv run tools/fzgx.py sync                       # loads 7,308 functions into .fzgx/ledger.db
uv run tools/fzgx.py restore                    # (optional, FRESH ledger only) load state/ledger.json history;
                                                # on an existing ledger it reverts newer rows: run `fzgx sync` after
```

## Agent workflow

Rules that hold for everyone:

- Never commit anything from `orig/` or `build/`; never commit compilers.
- Never push except through the approved `main` publisher or the coordinating
  assistant's scoped local fork PR authorization in `AGENTS.md`. Matchers never
  push. Local policy changes must stay out of upstream PRs.
- Commit completed work before reporting it finished, including tooling, provenance,
  and dependent source changes required by generated matches. A working-tree hash
  check does not prove that an incomplete commit will build in CI.
- Never delete `build/` or `.fzgx/`. `.claude/settings.json` denies `rm -r`,
  `git clean/checkout/restore/reset/stash/rebase/push` and `ninja -t clean`
  for every agent in this repo. If the build looks broken, run
  `python3 configure.py && ninja build/GFZE01/ok` and report; do not "clean".
- Matchers edit only their own unit, and only through `write_unit`. Headers,
  names and splits belong to the librarian.
- No hardcoded addresses (`fzgx lint` A1/A2). Assembly only with the original-assembly evidence
  `docs/ASM_POLICY.md` requires (lint A3); matchers never add it.
- Symbols are addressed by name; the REL entry points `_prolog`/`_epilog`
  exist in every module and must be written `module:name` (e.g. `title:_epilog`).
- While a batch runs, never call `configure.py`, `ninja` or `dtk` by hand: go through
  `fzgx verify` or `oracle.build_lock()`. Two concurrent splits kill each other (exit 137)
  and a broken baseline makes a bisect blame every pending unit. Verification holds
  submit.lock then the build lock; after a failed incremental build it establishes a
  known-good baseline before bisection. Never wrap verify in another submit.lock.

## Layout

- `config/GFZE01/` — dtk config, per-module `symbols.txt`/`splits.txt`, `units.json` (generated units, read by `configure.py`).
- `src/rel/<module>/<tu>.c` — one file per recovered translation unit, functions in retail
  order as blocks between `/* fzgx:begin NAME */ … /* fzgx:end NAME */` markers (tooling-owned;
  never hand-edit the markers). Every block is compiled as its own generated unit
  (`build/GFZE01/gen/…`, one split range per function) so the link and the oracle stay per
  function; `fzgx tu-check rel/<module>/<tu>.c` compiles the whole file as one unit (the goal
  state). Agents edit private work copies under `.fzgx/work/`; `submit` splices a block in.
  `src/dol/` and modules without a TU map keep one file per function (`fzgx tu-migrate --module M`
  converts a module once `tus.json` exists).
- `include/` — shared headers (generated per module/TU; see readability tooling).
- `tools/fzgx/` — ledger, carve, oracle, context, lint; `tools/linecrypt.py`, `tools/avlz.py`, `tools/prepare_orig.py`.
- `.fzgx/reports/` — per-batch reports (local, not committed, like SPEC.md); `state/ledger.json` — committed ledger snapshot.
