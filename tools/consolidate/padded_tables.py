#!/usr/bin/env python3
"""List initialised objects whose non-zero contents sit in u8 padding.

A struct recovered from a few accesses names the fields that were read and pads the rest with `u8 pad_X[N]`. When such an
object is defined with data, numbers wider than a byte end up written as big-endian bytes: the retail build is right, a
little-endian host reads them wrong. Usage: padded_tables.py [--all]   (--all also lists padding of 4 bytes or less)
"""
import re
import subprocess
import sys

FILES = subprocess.run(["git", "ls-files", "src/*.c", "include/*.h"], capture_output=True, text=True).stdout.split()
STRUCT = re.compile(r"typedef struct\s*(?:\w+\s*)?\{([^{}]*)\}\s*(\w+)\s*;")
PAD = re.compile(r"\bu8\s+(pad_?\w*)\s*\[\s*(\w+)\s*\]")
DEFINITION = re.compile(r"^(?!extern|typedef)(?:static\s+|const\s+)*(\w+)\s+(\w+)\s*(?:\[[^\]]*\]\s*)*(?:__attribute__\(\(.*?\)\)\s*)?=\s*\{", re.M)


def initializer(text, start):
    depth = 0
    for i in range(start, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if not depth:
                return text[start:i + 1]
    return text[start:]


def main():
    limit = 0 if "--all" in sys.argv else 4
    texts = {f: open(f, encoding="utf-8", errors="surrogateescape").read() for f in FILES}
    padded = {}
    for text in texts.values():
        for body, name in STRUCT.findall(text):
            size = max((int(n, 0) for _, n in PAD.findall(body) if re.fullmatch(r"0x[0-9A-Fa-f]+|\d+", n)), default=0)
            if size > limit:
                padded[name] = max(size, padded.get(name, 0))
    found = 0
    for path, text in texts.items():
        for m in DEFINITION.finditer(text):
            if m[1] not in padded:
                continue
            body = initializer(text, m.end() - 1)[1:-1]
            groups = re.findall(r"\{([^{}]*)\}", body)
            nonzero = [n for g in groups for n in re.findall(r"\b(0x[0-9A-Fa-f]+|\d+)U?\b", g) if int(n, 0)]
            if nonzero:
                found += 1
                print(f"{path}:{text.count(chr(10), 0, m.start()) + 1} {m[1]} {m[2]} (padding {padded[m[1]]:#x}, {len(nonzero)} non-zero)")
    print(f"{found} objects with data in padding")


if __name__ == "__main__":
    main()
