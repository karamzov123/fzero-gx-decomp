# Contributing

Every function of the game matches, so there is nothing left to claim. What helps now is making the source easier to read, easier to
port and better explained, while all three regions keep rebuilding byte for byte.

## What helps

| Kind of change | Where to start |
|---|---|
| Names and types: a clearer name, a constant instead of a number, a struct instead of a cast | any file you know something about; say what the name is based on |
| Comments that say what a function is for | [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) lists what each file does |
| Faults found while porting: 64 bits, byte order, undefined behaviour | [docs/PLATFORM_BOUNDARY.md](docs/PLATFORM_BOUNDARY.md) |
| Evidence for lost code and for the last two compiler workarounds | [docs/LOST_CODE.md](docs/LOST_CODE.md), [docs/ASM_POLICY.md](docs/ASM_POLICY.md) 3b |
| Open work with its known obstacles | [docs/BACKLOG.md](docs/BACKLOG.md) |

A one-line fix is welcome. For a change that touches many files, open a discussion first, so that two people do not do the same work.

## Check a change

You need your own copy of the game; see the README for the setup.

```sh
python3 configure.py --version GFZE01 && ninja   # must end with "16 files OK"
python3 configure.py --version GFZP01 && ninja   # Europe, if you have the disc
python3 configure.py --version GFZJ01 && ninja   # Japan, if you have the disc
uv run tools/fzgx.py lint                        # must report 0 findings
```

If you have only one region, say so in the pull request. A maintainer builds the others.

When a change breaks the match, find the function first:

```sh
python3 tools/consolidate/diff_fn.py             # lists the functions that differ
```

[objdiff](https://github.com/encounter/objdiff) shows the instructions side by side; `configure.py` writes its project file.
The compiler is sensitive to things that do not change the meaning: the order of declarations, a cast, a temporary, and in six files
even the line number. [docs/MWCC_IDIOMS.md](docs/MWCC_IDIOMS.md) explains the common cases.

These checks need no game files and run for every pull request, forks included:

```sh
python3 tools/consolidate/callargs.py            # arguments that a call drops
python3 tools/consolidate/byteoffs.py            # byte offsets that are wrong with 64-bit pointers
python3 tools/consolidate/bounds.py              # accesses out of bounds (configure all three versions first)
python3 tools/consolidate/hostlink.py --types --undefined
python3 tools/consolidate/hostgx.py
```

With a disc image in `orig/`, `hostrun.py` and `hostmodel.py` in the same folder run parts of the game on your machine.

## Rules

- **The bytes stay the same** in all three regions. A correction of the original's behaviour goes under `#ifndef __MWERKS__`, so
  only other compilers see it, with a comment that says what the original does.
- **Write what the original programmers could have written.** Code whose only purpose is to steer the compiler needs a
  marker and a maintainer's approval ([docs/ASM_POLICY.md](docs/ASM_POLICY.md)). `goto` and `volatile` need a reason in a comment.
- **Do not guess silently.** If a name or type is inferred, write in the pull request what it rests on: a string, an access, a caller,
  another region, another game.
- **No game data.** Never commit disc files, extracted assets, compilers or memory dumps.
- **Other projects' code** needs a compatible licence and a line in [docs/RESOURCES.md](docs/RESOURCES.md). Leaked source is never accepted.
- Do not edit generated headers (`include/rel/<module>/globals.h` and its neighbours that say so at the top) by hand.

The full list is in [docs/CODING_RULES.md](docs/CODING_RULES.md).

## Review

- A pull request needs green checks and one approval from someone other than its author.
- A maintainer builds pull requests from forks in all three regions before merging, because the build container holds game files and
  never runs for them.
- Merges are merge commits, so your commits keep your name.
- Tools that write code, AI included, are allowed. You answer for the result: read it, understand it, and check it as above.
