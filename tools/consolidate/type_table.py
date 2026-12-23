#!/usr/bin/env python3
"""Rewrite an object that is defined as raw bytes with a typed initializer.

type_table.py FILE SYMBOL "TYPE DIMS" LAYOUT
  LAYOUT is a nested description of one element: a letter per scalar (b s8, B u8, h s16, H u16, i s32, I u32 in hex, f f32,
  x an alignment byte the compiler adds, which must be zero),
  `[..]` for a struct or array, a count before an item repeats it. Vec3[8] is "[3f]"; {u8[4]; Vec3} is "[[4B][3f]]".
The bytes come from the three gated regional builds (build/r2/<region>, see gate.sh) and must be the same in all of them.
"""
import re
import struct
import subprocess
import sys

OBJDUMP = "build/r2/GFZE01/build/binutils/powerpc-eabi-objdump"
SIZES = {"b": 1, "B": 1, "h": 2, "H": 2, "i": 4, "I": 4, "f": 4, "x": 1}


def object_bytes(region, path, symbol):
    obj = f"build/r2/{region}/build/{region}/{path[:-2]}.o"
    for line in subprocess.run([OBJDUMP, "-t", obj], capture_output=True, text=True).stdout.splitlines():
        part = line.split()
        if part and part[-1] == symbol and "*UND*" not in part:
            section = next(p for p in part if p.startswith("."))
            start, size = int(part[0], 16), int(part[-2], 16)
            break
    else:
        return None
    dump = subprocess.run([OBJDUMP, "-s", "-j", section, obj], capture_output=True, text=True).stdout
    data = bytearray()
    for line in dump.splitlines():
        m = re.match(r" ([0-9a-f]+) ((?:[0-9a-f]{2,8} ){1,4})", line)
        if m:
            data += bytes.fromhex(m[2].replace(" ", ""))
    return bytes(data[start:start + size])


def parse(text):
    def group(i):
        items = []
        while i < len(text) and text[i] != "]":
            count = re.match(r"\d*", text[i:])[0]
            i += len(count)
            if text[i] == "[":
                item, i = group(i + 1)
            else:
                item = text[i]
            i += 1
            items += [item] * int(count or 1)
        return items, i
    return group(0)[0][0]


def number(kind, raw):
    if kind != "f":
        value = struct.unpack(">" + kind, raw)[0]
        return f"0x{value:08X}" if kind == "I" else str(value)
    value = struct.unpack(">f", raw)[0]
    if value != value or value in (float("inf"), float("-inf")):
        raise SystemExit("not a finite float: wrong layout?")
    for digits in range(1, 10):
        text = f"{value:.{digits}g}"
        if struct.pack(">f", float(text)) == raw:
            break
    if "e+" in text:
        text = f"{value:.0f}"
    if "e" not in text and "." not in text:
        text += ".0"
    return text + "f"


def emit(item, data, pos):
    if item == "x":
        if data[pos]:
            raise SystemExit(f"alignment byte at {pos:#x} is not zero")
        return None, pos + 1
    if isinstance(item, str):
        return number(item, data[pos:pos + SIZES[item]]), pos + SIZES[item]
    out = []
    for sub in item:
        text, pos = emit(sub, data, pos)
        if text is not None:
            out.append(text)
    return "{" + ", ".join(out) + "}", pos


def main():
    path, symbol, declaration, layout = sys.argv[1:]
    images = {r: object_bytes(r, path, symbol) for r in ("GFZE01", "GFZP01", "GFZJ01")}
    data = images["GFZE01"]
    if not data or len(set(images.values())) != 1:
        raise SystemExit(f"{symbol}: regions differ or no data: {[(r, d and len(d)) for r, d in images.items()]}")
    base, dims = re.fullmatch(r"(.*?)((?:\[\w*\])*)", declaration).groups()
    item, rows, pos = parse(layout), [], 0
    while pos < len(data):
        text, pos = emit(item, data, pos)
        rows.append(text)
    if pos != len(data):
        raise SystemExit(f"{symbol}: element size does not divide {len(data):#x}")
    source = open(path, encoding="utf-8", errors="surrogateescape").read()
    m = re.search(rf"^(const )?\w+ {symbol}(?:\[\w*\])* ?((?:__attribute__\(\(.*?\)\))?) ?= ?\{{.*?\}};\n", source, re.M | re.S)
    if dims:
        body = "{\n" + "".join(f"    {r},\n" for r in rows) + "}"
    else:
        body = rows[0]
    new = f"{m[1] or ''}{base} {symbol}{dims}{' ' + m[2] if m[2] else ''} = {body};\n"
    open(path, "w", encoding="utf-8", errors="surrogateescape").write(source[:m.start()] + new + source[m.end():])
    print(f"{symbol}: {len(rows)} elements, {len(data):#x} bytes")


if __name__ == "__main__":
    main()
