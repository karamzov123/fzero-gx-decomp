#!/usr/bin/env python3
"""List prototypes written twice: one for MWCC and one for other compilers.

  #ifdef __MWERKS__ / extern s32 f(s16); / #else / extern s32 f(s32); / #endif

The host form agrees with the definition, the MWCC form is what a caller needed to match. hostlink.py sees only the host form,
so these pairs hide a disagreement. Usage: proto_pairs.py [FILE...]
"""
import re
import subprocess
import sys

COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
DECLARATIONS = re.compile(r"(?:extern\b[^;{}#]*;\s*)+")


def read(path):
    return open(path, encoding="utf-8", errors="surrogateescape").read()


def pairs(text):
    """(start line, end line, MWCC text, host text) of each block that only declares, lines counted from 0."""
    lines, i = text.split("\n"), 0
    while i < len(lines):
        if lines[i].strip() == "#ifdef __MWERKS__":
            j = i + 1
            while j < len(lines) and not lines[j].lstrip().startswith("#"):
                j += 1
            k = j + 1
            while k < len(lines) and not lines[k].lstrip().startswith("#"):
                k += 1
            if k < len(lines) and lines[j].strip() == "#else" and lines[k].strip().startswith("#endif"):
                mw, host = "\n".join(lines[i + 1:j]), "\n".join(lines[j + 1:k])
                if all(DECLARATIONS.fullmatch(COMMENT.sub("", s).strip() + "\n") for s in (mw, host)):
                    yield i, k, mw, host
        i += 1


def main():
    files = sys.argv[1:] or subprocess.run(["git", "ls-files", "src/*.c"], capture_output=True, text=True).stdout.split()
    total = 0
    for f in files:
        for start, _, mw, host in pairs(read(f)):
            total += 1
            print(f"{f}:{start + 1}\n  - {mw.strip()}\n  + {host.strip()}")
    print(f"{total} prototype pairs")


if __name__ == "__main__":
    main()
