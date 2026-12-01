#!/usr/bin/env python3
"""Write the linker command file of a REL partial link that dead-strips.

Usage: rel_forceactive.py IN.lcf OUT.lcf ALLOW.txt @OBJECTS.rsp

The retail RELs were linked with dead-stripping: a static function that the compiler inlined
at every call is not in the retail code, but the literals it created are still at the place of
its definition (replay .rodata 0x0, main_rel .data 0x1EF68). Every shipped MWCC emits the code
of such a function, so only the link can have removed it. A function with no caller is still
in retail (main_rel fn_1_8CA20). The roots of the original link are not known. This script
assumes that they were the global symbols, the smallest root set that keeps such functions
when they are global: the FORCEACTIVE block of IN.lcf is replaced by every global symbol that
the objects define. Local symbols with no reference are then removed by `-strip_partial`.

A library is the exception: the messages of public CRI calls such as mwPlyAttachM2v are in
movie_module's .rodata, in the order that MWCC gives them, and the calls are not in its code, so
the retail link removed global functions of a library that nothing called. A global name in
ALLOW.txt (config/<version>/<module>/strip_allow.txt, a missing file is an empty list) is not a
root. tools/rel_strip_check.py reads the same list.
"""
import struct
import sys


def symbols(path):
    """Yield (name, binding, type, section index) for each symbol of an ELF file."""
    data = open(path, "rb").read()
    if data[:4] != b"\x7fELF":
        return
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", data, 0x2E)
    for i in range(shnum):
        sh = struct.unpack_from(">IIIIIIIIII", data, shoff + i * shentsize)
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        stroff = struct.unpack_from(">IIIIIIIIII", data, shoff + sh[6] * shentsize)[4]
        for off in range(sh[4] + 16, sh[4] + sh[5], 16):
            name, _value, _size, info, _other, shndx = struct.unpack_from(">IIIBBH", data, off)
            end = data.index(b"\0", stroff + name)
            yield data[stroff + name:end].decode(), info >> 4, info & 0xF, shndx


def global_symbols(path):
    # Skip local, undefined, and section/file symbols.
    return [name for name, binding, kind, shndx in symbols(path) if binding and shndx and kind <= 2]


def allowed(path):
    # Names that the dead-stripping link may remove: one per line, `#` starts a comment.
    try:
        return {line.split("#")[0].strip() for line in open(path)} - {""}
    except FileNotFoundError:
        return set()


def main():
    lcf_in, lcf_out, allow_path, rsp = sys.argv[1:5]
    objects = open(rsp.lstrip("@")).read().split()
    head = open(lcf_in).read().split("FORCEACTIVE")[0]
    seen = allowed(allow_path)
    lines = []
    for obj in objects:
        for name in global_symbols(obj):
            if name not in seen:
                seen.add(name)
                lines.append(f"    {name}\n")
    with open(lcf_out, "w", newline="\n") as f:
        f.write(head + "FORCEACTIVE\n{\n" + "".join(lines) + "}\n")


if __name__ == "__main__":
    main()
