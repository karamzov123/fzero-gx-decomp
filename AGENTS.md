# Instructions for coding agents

Read `CLAUDE.md` for the state of the project and its rules, and `CONTRIBUTING.md` for the checks. This file adds what holds for agents only.

- Work on a branch in your own worktree. Never touch another checkout's uncommitted changes.
- Every function matches. Do not start matching, repair or search batches, and do not start agent fleets.
- Commit finished work before reporting it, with everything it needs to build.
- Do not push. `tools/fleet_integrator.py` publishes a clean, verified local `main` (see `PROJECT_MEMORY.md`).
- Do not create GitHub issues. Answer or close them only when the owner asks.
- Do not change personal configuration, credentials or tool approval settings.
- Validate a tool change on real functions: the compiler, object diffs, lint and the hashes. `tests/` holds the few existing tool tests; do not add more.
- Report what you ran and what it printed. A check that was skipped was not passed: `hostrun.py` and `hostmodel.py` exit with status 3 when
  they could not run everything.

The instructions of the matching phase are in `docs/history/AGENTS-matching-era.md`. They no longer apply.
