## What changes, and why

<!-- One or two sentences. For a new name or type, say what it is based on: a string, an access, a caller, another game. -->

## Checks

- [ ] `ninja` ends with `16 files OK` for GFZE01, GFZP01 and GFZJ01 (say which ones you could run)
- [ ] `uv run tools/fzgx.py lint` reports 0 findings
- [ ] No game data, disc files or compilers are included
- [ ] No new code whose only purpose is to steer the compiler (or it is marked and explained, `docs/ASM_POLICY.md`)
