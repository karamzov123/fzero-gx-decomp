#!/usr/bin/env python3
"""GC/1.3.2cri: a model of the compiler CRI built ADX and AHX with, made from the stock GC/1.3.2.

    python3 tools/cri_compiler.py COMPILERS/GC/1.3.2 COMPILERS/GC/1.3.2cri

CRI's version strings give only `MW2407` for the compiler (the rest names the Dolphin SDK), and no known build
behaves like retail. This is NOT CRI's binary: it is the stock compiler with one alias rule changed, inferred from retail. The home
slot of a stack-passed parameter counts as reachable through any pointer, so its load is not moved across a store.
Evidence and scope: docs/CRI_COMPILER.md. Both files are checked by sha256; nothing here is redistributed.
"""

import hashlib
import os
import shutil
import struct
import sys
from pathlib import Path

STOCK = "7cbae0a5bd81e07d7fa8975bbc4e969b5dea265cc29c5ee6bae0453a6e25f225"
PATCHED = "7b47f344ad7ac6583b6b5f2578681cfe9b062cb4ea95a5bea432c28e64f7f918"

# make_alias (0x511F50) ends in a switch on the object's kind. The case for locals goes to its end; it now goes to RULE:
#     for (list = arguments; list; list = list->next)
#         if (list->object == object) goto add_to_worst_case;   (the code every global already reaches)
#     goto end;
RULE_FILE_OFFSET = 0x17C9BC  # unused padding after the last function, 0x57D5BC when loaded
RULE = bytes.fromhex("a1788a5e00" "85c0" "0f847d4bf9ff" "396804" "0f84594bf9ff" "8b00" "ebeb")
CASE_FILE_OFFSET = 0x1B9200  # jump table entry of DLOCAL
CASE = (0x512146, 0x57D5BC)
TEXT_SIZE_FILE_OFFSET = 0x180  # .text's size in memory, extended to its size in the file so that RULE is loaded
TEXT_SIZE = (1557948, 1558016)


def patch(stock: bytes) -> bytes:
    if hashlib.sha256(stock).hexdigest() != STOCK:
        raise SystemExit("cri_compiler: this is not the stock GC/1.3.2 mwcceppc.exe")
    out = bytearray(stock)
    out[RULE_FILE_OFFSET:RULE_FILE_OFFSET + len(RULE)] = RULE
    for offset, (old, new) in ((CASE_FILE_OFFSET, CASE), (TEXT_SIZE_FILE_OFFSET, TEXT_SIZE)):
        assert struct.unpack_from("<I", out, offset)[0] == old
        struct.pack_into("<I", out, offset, new)
    if hashlib.sha256(out).hexdigest() != PATCHED:
        raise SystemExit("cri_compiler: unexpected result")
    return bytes(out)


def main() -> None:
    stock, output = Path(sys.argv[1]), Path(sys.argv[2])
    compiler = patch((stock / "mwcceppc.exe").read_bytes())
    output.mkdir(parents=True, exist_ok=True)
    for file in stock.iterdir():
        if file.is_file() and file.name != "mwcceppc.exe":
            shutil.copy(file, output / file.name)
    (output / "mwcceppc.exe").write_bytes(compiler)
    os.chmod(output / "mwcceppc.exe", 0o755)
    os.utime(output)


if __name__ == "__main__":
    main()
