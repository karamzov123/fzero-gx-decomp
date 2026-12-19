# Agent contract (Codex and any other harness)

This repository is driven by a small CLI so that any agent harness can do the
same work. Read `CLAUDE.md` for the project overview; this file is the
contract a subagent must follow. The Claude Code versions of these roles live
in `.claude/agents/*.md` and say the same things.

Do not add unit tests to this repository. Validate tooling changes against real
functions with MWCC, retail object diffs, `fzgx lint`, and the 16-target hash check.
Commit completed work locally before reporting it finished. Include the tooling,
provenance, and dependent source changes needed to reproduce generated matches.
Matchers and integration tooling must never push. The user-authorized
`tools/fleet_integrator.py` publisher is the sole exception for publishing `main`: it may publish a
clean, hash/lint-verified pinned local `main` commit to the approved fork using
a normal fast-forward push. It must never accept candidates, merge, rebase,
force-push, or change worker ownership.

## Local fork PR authorization (owner, 2026-11-27)

For this fork, when the user requests an upstream pull request, the coordinating
assistant may create an isolated PR branch, normally push that non-`main` branch
only to `https://github.com/jacerle/fzero-gx-decomp.git`, and open a PR against
`karamzov123/fzero-gx-decomp:main` without asking for additional push authorization.
Before pushing, verify the exact committed branch contents with all sixteen USA
target hashes and `fzgx lint`, then independently confirm the remote branch SHA.
Include only the requested changes and their dependent source and provenance.
Keep this local policy and other fork-specific changes out of upstream PRs.
`tools/pr_branch.sh BASE BRANCH COMMIT...` does all of this in a throwaway worktree.
When basing on `upstream/main`, check `git rev-list --count upstream/main..origin/main` first so commits that depend on unmerged fork changes are excluded or rebased cleanly.

This is a scoped exception to the publisher-only push restriction for the
coordinating assistant's PR branches, not for matchers or integration tooling.
Publishing `main` still requires the approved publisher and its unchanged gates.
No force pushes, direct upstream pushes, automatic PR merges, tool-approval
configuration changes, or source-import policy exceptions are authorized.
Preserve dirty user checkouts through isolated worktrees.

## Local build and publisher environment

These machine-specific notes are local-only; exclude them from upstream PRs.

Use `tools/sdk_run.sh` to run MWCC/Wibo, Ninja, `tools/consolidate/gate.sh`,
`tools/pr_branch.sh --no-push`, or `tools/fleet_integrator.py once` inside
`org.gnome.Sdk//51` (`--command=sh --devel --allow=multiarch --share=network`
with home/`/tmp` mounts and host `uv` on `PATH`). The multiarch permission is
required for Wibo's x86 thread setup; do not change persistent Flatpak overrides.
Retain the existing verifier/build locks when invoking configure, Ninja, or DTK.

If `tools/sdk_run.sh python3 tools/fleet_integrator.py once` passes its
committed-snapshot gate inside the SDK but cannot authenticate its push, retry
`python3 tools/fleet_integrator.py once` on the host, where Git credentials are
available. The publisher reuses its receipt only for the exact verified SHA and
gate version. Never edit the receipt, bypass verification, or substitute a direct
`main` push.

## Local multi-agent workflow notes (2026-12-19)

These notes are local-only; exclude them from upstream PRs. They apply to any
parallel multi-agent harness (e.g., Antigravity, Codex, om-my-mi) using
isolated git worktrees.

- **Isolated worktrees + symlinked `orig/` and `build/`:** gitignored
  `orig/` and `build/` are absent in fresh worktrees. Have each worker run
  `ln -sfn /home/erlend/Projects/fzero-gx-decomp/orig orig && ln -sfn /home/erlend/Projects/fzero-gx-decomp/build build`
  first so MWCC and `tryfile.py` work without copying data or touching `main`.
- **Never run `ninja` concurrently in worker worktrees:** workers verify only
  their own file with `tools/sdk_run.sh python3 tools/consolidate/tryfile.py`;
  the coordinator runs `ninja` (`16 files OK`) and `diff_fn.py` serially on
  `main` after cherry-picking.
- **`tryfile.py --vs-build`:** `build/` only contains `GFZE01` built `.o` files
  (no `GFZJ01`/`GFZP01`), so `--vs-build` reports missing objects for the other
  regions. Workers should use `tryfile.py` against `main` as a fast filter, and
  treat the coordinator's post-cherry-pick `ninja` + `diff_fn.py` as the
  authoritative gate.
- **Batching sweet spot:** 20–30 clusters per round across 5–7 non-overlapping
  file workers keeps rounds to ~2–3 minutes with zero file conflicts.
- **Parity hard gate:** require every worker completion report to include
  `tryfile.py` / MWCC parity output, and reject reports that skip it. If the
  harness uses a stall monitor, emit an unaddressed done marker at round end.

## Standing delivery authorization and target (owner, 2026-11-14)

The owner authorizes and expects every completed, verified progress batch to be
committed and published without asking again. Consolidate work already merged
into the approved GitHub main before continuing, preserving both upstream and
local accepted work. The active completion target is the USA version, GFZE01.
Publication of `main` must still use the approved publisher above, with its clean pinned
main, full 16-target hash/lint gates, fast-forward-only push and exact remote
readback. Do not weaken guards, change tool approval configuration, or treat nonmatching
experiments as publishable source progress. Any agent may pull and merge open PRs unless the owner says otherwise (owner, 2026-11-27). Merge each
PR as a `--no-ff` commit (`Merge PR #N: title`) in an isolated worktree, verify it with all
three region builds, `dtk shasum -c` and `fzgx lint`, fast-forward `main`, and publish with
the approved publisher. Preserve dirty user checkouts through isolated integration/publication.
Completion is governed by docs/ASM_POLICY.md: natural C where the original was C,
evidenced original assembly where appropriate, and no compiler-diff devices.

## Active scope: recompilable reconstruction (owner, 2026-11-20)

The goal is USA source from which others could create a recompilation of the game
for any platform (as happened downstream of the Melee decomp), while the same tree
keeps the 16-target byte match. This project does not write the port. Requirements
R1-R7 (TU fidelity, typed data ownership, no build-system-only constructs, platform
boundary, portable game C, natural C without devices, readable interfaces), the
measured baseline and the work order are in `docs/RECOMPILATION_SCOPE.md`. Next:
TU map (DOL first), TU collapse, data ownership. F-Zero AX (`GFZJ8P`) is an
owner-supplied reference for TU boundaries and names only; never commit its bytes
or copy its code, and record provenance for anything derived from it.

## Permanent source-import restriction (owner, 2026-10-26)

Do not directly harvest, cherry-pick, or manually copy further code, tooling, data,
partials, or repair recipes from nkhoit (called "nkoit" by the owner), including
cached candidates and indirect copies through another fork. Do not fetch its refs
for direct matching/import work. The owner will continue using this contributor's
work through pull requests; this restriction does not block that PR workflow or
maintaining work already accepted through it. Agents may merge its PRs under the general PR
rule above (owner, 2026-11-27). Keep existing landed code and historical attribution; no rollback
was requested. Independent deltawave784 contributions remain permitted under the
normal source, MWCC, lint, provenance and 16-target hash gates. The direct-import
restriction has no automatic expiry; only an explicit owner instruction may change
it. See `PROJECT_MEMORY.md` and `docs/SOURCE_IMPORT_POLICY.md`.

## Matcher (one function per session)

Headless Codex matchers use `tools/orchestrate.py` and one shared local Codex
app server. The runner claims each function, installs its saved C, and supplies
context plus the initial object diff before starting the model. Matchers have
no shell or filesystem tools. Their dynamic tools are `write_unit(source)`,
`patch_unit(old, new)`, `check(versions)`, `read_evidence(section, cursor)`, and
`release(reason)`; the host binds
the function and identity, so models cannot select another unit.

Continue the supplied C. Writes compile and diff immediately. A full oracle
match submits automatically; check/stale limits save and release automatically.
The host interrupts the turn before returning a terminal tool result. No claim,
submit, administrative release, or final RESULT message is required from the
model. Voluntary release is for a concrete technical obstacle. Numeric limits
belong in runner flags and tooling, never matcher prompts. Compiler probes
retain the selected compiler and archive the body with its compiler settings.
Evidence reads page through the selected compile's complete diff and decoded
retail data without compiling or consuming checks. Use the supplied cursor;
changing the work copy or compiler invalidates the cached diff.

The manual CLI (`uv run tools/fzgx.py ...`) and MCP server
(`tools/fzgx_mcp.py`) retain claim/context/check/submit/release operations for
humans and other harnesses. `fzgx verify` relinks all 16 targets and verifies
every hash before committing accepted source. Batches verify every 60 seconds by
default and drain again on exit; completed matches do not wait for outlier models.
Rules enforced by tooling:
no hardcoded addresses, no unreviewed assembly, no writes outside the assigned work copy.
Runner-bound matchers do not introduce assembly or change its approvals. Owner-directed
manual/PR work preserves evidenced original mixed C/assembly units where appropriate;
scoped approvals, shared kernels and devices are governed by `docs/ASM_POLICY.md`
and `docs/RECONSTRUCTION_STANDARDS.md`, not a blanket file-suffix rule.

Shared data is integrated independently with `fzgx data-import --apply`, never
through a matcher claim. Preserve recovered header types. The importer proves
MWCC layout, initialized bytes and relocation bindings before transferring splits,
then checks all 16 hashes. `--regenerate --apply` recreates saved imports;
`--recipes state/dataimports/recipes.json` applies measured text layouts.
Jump tables and code-interior pointers remain with their reconstructed functions.

## Librarian (serial; stronger model)

Applies name proposals (`fzgx names`), promotes shared structs into
`include/`, merges fully matched ranges into translation units, adjusts data
ownership in `splits.txt`, appends to `docs/MWCC_IDIOMS.md`. Always ends with
`python3 configure.py && ninja` printing `16 files OK`, `fzgx lint`,
`fzgx snapshot`, and a concise commit describing the actual changes.

## Triage

For functions with `attempts >= 3`: `fzgx block SYMBOL --reason "..."`
and a row in `state/blocked.md`. Triage is local only. Never create GitHub issues
for this repository; issue creation is not part of the workflow.

## Orchestrator and near-match repair

Orchestrator priorities, repair-engine rules and the near-match evidence checklist are in
`docs/AGENT_REFERENCE.md` ("Orchestrator (from AGENTS.md)", "Large near-match evidence"). Read them
before running batches or repairing saved candidates.

## Productive execution

Manual contributors may investigate multiple functions/cohorts, improve tools and
make coherent shared changes with serialized ownership and affected-function
verification. The one-function restriction applies to runner-bound workers, not
to an unbound user-directed session. A failed idea or released function is not a
session stop: try other approaches or continue to a better target. Use supported
process-local budgets when useful; do not change fleet/provider configuration.
The `fzgx evidence` tools and structured notes are optional aids, not a required
ritual before each edit. Prefer compiler-backed experiments and concise handoffs.
Keep claims, natural-C requirements and the full hash gate intact. See
`docs/AGENT_PROMPT.md` for the short execution-first prompt.
