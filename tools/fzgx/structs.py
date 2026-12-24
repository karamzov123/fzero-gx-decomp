"""Struct layout recovery for globals, from every access in a module's disassembly.

For a global G we look at each function that materialises G's address
(`lis rA, G@ha` / `addi rB, rA, G@l`, or a direct `lwz rB, G@l(rA)` when G
holds a pointer) and then follow the base register through memory accesses
`lwz/stw/lhz/lha/sth/lbz/stb/lfs/stfs/lfd/stfd rX, off(rB)` until rB is
overwritten. Two shapes emerge:

  object   G is the struct itself: fields at G+off
  pointer  G holds a pointer; fields are at (*G)+off

Output: {"kind": ..., "fields": {off: {"width": 4, "float": bool, "loads": n, "stores": n}},
         "users": [function names]}, plus a C typedef skeleton with fields
named by offset (`u32 unk_3C;`) that a librarian can rename.
"""

from __future__ import annotations

import json
import os

import re
from collections import defaultdict
from pathlib import Path
from typing import Dict, List, Optional, Tuple

from .project import Project

ACCESS_RE = re.compile(r"^(l|st)(wz|w|hz|ha|h|bz|b|fs|fd)(u|x)?\s+(r|f)(\d+),\s*(-?0x[0-9a-fA-F]+|-?\d+)\((r\d+)\)")
INDEXED_RE = re.compile(r"^(l|st)(wz|w|hz|ha|h|bz|b|fs|fd)x\s+(r|f)(\d+),\s*(r\d+),\s*(r\d+)$")
WIDTH = {"wz": 4, "w": 4, "hz": 2, "h": 2, "ha": 2, "bz": 1, "b": 1, "fs": 4, "fd": 8}
OP_WIDTH = {"lwz": 4, "lhz": 2, "lha": 2, "lbz": 1, "lfs": 4, "lfd": 8, "stw": 4, "sth": 2, "stb": 1, "stfs": 4, "stfd": 8}
DEF_RE = re.compile(r"^(\w+)\s+r(\d+)")  # first operand register is the destination for most ops
NO_DEF = {"stw", "sth", "stb", "stfs", "stfd", "stwu", "stwx", "sthx", "stbx", "stfsx", "cmpw", "cmpwi", "cmplw",
          "cmplwi", "b", "bl", "beq", "bne", "blt", "bgt", "ble", "bge", "bdnz", "blr", "bctr", "bctrl", "mtctr", "mtlr"}


def _insn(line: str) -> str:
    return line.split(": ", 1)[1] if ": " in line else line


def analyze(p: Project, module: str, symbol: str) -> Dict[str, object]:
    fields: Dict[Tuple[str, int], Dict[str, object]] = defaultdict(
        lambda: {"width": 0, "float": False, "fops": 0, "loads": 0, "stores": 0, "widths": {}, "signed": False})
    users: List[str] = []
    kinds = defaultdict(int)
    indexed: Dict[int, Dict[str, object]] = defaultdict(lambda: {"n": 0, "signed": False, "fops": 0})
    stride_seen: Dict[str, int] = {}
    for fn in p.function_asm(module).values():
        if symbol not in fn.refs:
            continue
        used = False
        base: Dict[str, tuple] = {}  # register -> (kind, delta): kind "object" | "pointer", delta added to offsets
        derived: Dict[str, tuple] = {}  # register -> ("field", kind, off): pointee of a pointer field
        pending_ha: Dict[str, bool] = {}
        strides: Dict[str, int] = {}    # register -> stride from `mulli rT, rIdx, S` (or slwi)
        for line in fn.asm:
            ins = _insn(line)
            m = re.match(rf"^lis r(\d+), {re.escape(symbol)}@ha", ins)
            if m:
                pending_ha[f"r{m.group(1)}"] = True
                continue
            m = re.match(rf"^addi r(\d+), r(\d+), {re.escape(symbol)}@l", ins)
            if m and f"r{m.group(2)}" in pending_ha:
                base[f"r{m.group(1)}"] = ("object", 0)
                continue
            m = re.match(r"^(addi|subi) r(\d+), r(\d+), (-?0x[0-9a-fA-F]+|-?\d+)$", ins)
            if m and f"r{m.group(3)}" in base:
                k, d = base[f"r{m.group(3)}"]
                imm = int(m.group(4), 0) * (-1 if m.group(1) == "subi" else 1)
                base[f"r{m.group(2)}"] = (k, d + imm)
                continue
            m = re.match(r"^mr r(\d+), r(\d+)$", ins)
            if m and f"r{m.group(2)}" in base:
                base[f"r{m.group(1)}"] = base[f"r{m.group(2)}"]
                continue
            if m and f"r{m.group(2)}" in derived:
                derived[f"r{m.group(1)}"] = derived[f"r{m.group(2)}"]
                continue
            m = re.match(r"^mulli r(\d+), r\d+, (-?0x[0-9a-fA-F]+|-?\d+)$", ins) or \
                re.match(r"^slwi r(\d+), r\d+, (\d+)$", ins)
            if m:
                v = int(m.group(2), 0)
                strides[f"r{m.group(1)}"] = (1 << v) if ins.startswith("slwi") else v
                continue
            m = re.match(r"^add\.? r(\d+), r(\d+), r(\d+)$", ins)
            if m:
                ra, rb, rd = f"r{m.group(2)}", f"r{m.group(3)}", f"r{m.group(1)}"
                pair = (ra, rb) if ra in base and rb in strides else ((rb, ra) if rb in base and ra in strides else None)
                if pair:
                    k, d = base[pair[0]]
                    base[rd] = (k, d)  # element [i]: same layout, offsets relative to the element
                    if d == 0:  # an index applied inside the record (delta != 0) is a sub-array, not the record stride
                        stride_seen[k] = stride_seen.get(k, 0) or strides[pair[1]]
                    continue
                # index applied to a pointer loaded from the materialised address: element [i] of the pointee
                pair = (ra, rb) if ra in derived and rb in strides else ((rb, ra) if rb in derived and ra in strides else None)
                if pair:
                    tag = derived[pair[0]]
                    derived[rd] = tag
                    if tag == ("field", "object", 0):
                        stride_seen["derived0"] = stride_seen.get("derived0", 0) or strides[pair[1]]
                    continue
            # direct access through the symbol, with an optional displacement: op rX, (sym+0x3c)@l(rA) or sym@l(rA)
            # the update forms (`stwu r0, sym@l(r3)`: the store that also materialises the address)
            # access the same field as their plain forms
            m = re.match(rf"^(lwz|lhz|lha|lbz|lfs|lfd|stw|sth|stb|stfs|stfd)u? [rf](\d+), \(?{re.escape(symbol)}(?:\s*\+\s*(0x[0-9a-fA-F]+|\d+))?\)?@l\(r(\d+)\)", ins)
            if m and f"r{m.group(4)}" in pending_ha:
                off = int(m.group(3), 0) if m.group(3) else 0
                f = fields[("object", off)]
                f["width"] = max(f["width"], OP_WIDTH[m.group(1)])
                f["widths"][OP_WIDTH[m.group(1)]] = f["widths"].get(OP_WIDTH[m.group(1)], 0) + 1
                f["signed"] = f["signed"] or m.group(1) == "lha"
                f["fops"] += m.group(1) in ("lfs", "lfd", "stfs", "stfd")
                f["loads" if m.group(1).startswith("l") else "stores"] += 1
                if m.group(1) == "lwz":
                    base[f"r{m.group(2)}"] = ("pointer", 0)
                kinds["object"] += 1
                used = True
                continue
            # register-indexed element of the object itself (`lhax r0, rBase, rIdx`): an array
            mx = INDEXED_RE.match(ins)
            if mx:
                op, w, _, _, ra, rb = mx.groups()
                hit = [r for r in (ra, rb) if base.get(r) == ("object", 0)]
                if len(hit) == 1:
                    e = indexed[WIDTH[w]]
                    e["n"] += 1
                    e["signed"] = e["signed"] or w == "ha"
                    e["fops"] += w in ("fs", "fd")
                    kinds["object"] += 1
                    used = True
            m = ACCESS_RE.match(ins)
            if m:
                op, w, _, rf, rn, off, rb = m.groups()
                if rb in base:
                    bk, bd = base[rb]
                    off = int(off, 0) + bd
                    key = (bk, off)
                    f = fields[key]
                    f["width"] = max(f["width"], WIDTH[w])
                    f["widths"][WIDTH[w]] = f["widths"].get(WIDTH[w], 0) + 1
                    f["signed"] = f["signed"] or w == "ha"
                    f["fops"] += w in ("fs", "fd")
                    f["loads" if op == "l" else "stores"] += 1
                    kinds[bk] += 1
                    used = True
                    if op == "l" and w in ("wz", "w") and rf == "r":
                        # pointer field: the loaded register now addresses the pointee; record its fields under ("field", off)
                        dest = f"r{rn}"
                        tag = ("field", bk, off)
                        base.pop(dest, None)  # a load into the base register itself replaces it
                        derived[dest] = tag
                        pending_ha.pop(dest, None)
                        continue
                elif rb in derived:
                    off = int(off, 0)
                    key = (derived[rb], off)
                    f = fields[key]
                    f["width"] = max(f["width"], WIDTH[w])
                    f["widths"][WIDTH[w]] = f["widths"].get(WIDTH[w], 0) + 1
                    f["signed"] = f["signed"] or w == "ha"
                    f["fops"] += w in ("fs", "fd")
                    f["loads" if op == "l" else "stores"] += 1
                    used = True
                if op == "l" and rf == "r":
                    dest = f"r{rn}"
                    if dest != rb or rb not in derived:
                        derived.pop(dest, None)
                    if dest in base and dest != rb:
                        base.pop(dest, None)
            d = DEF_RE.match(ins)
            if d and d.group(1) not in NO_DEF:
                reg = f"r{d.group(2)}"
                if reg in base:
                    base.pop(reg, None)
                if reg in derived and not (m and f"r{m.group(5)}" == reg and m.group(1) == "l" and m.group(7) in base):
                    derived.pop(reg, None)
                pending_ha.pop(reg, None)
        if used:
            users.append(fn.symbol.name)
    size = p.symbols(module)[symbol].size if symbol in p.symbols(module) else 0
    # a word-sized global whose loaded value is ever dereferenced is a pointer; the direct
    # loads/stores of the pointer itself must not outvote the accesses through it
    if size <= 8 and kinds.get("pointer", 0) > 0:
        kind = "pointer"
    else:
        kind = "pointer" if kinds.get("pointer", 0) > kinds.get("object", 0) else "object"
    # a slot touched through both integer and float ops (type punning, unions, the odd
    # zero-store) is typed by the majority of its accesses
    for f in fields.values():
        f["float"] = f["fops"] * 2 > f["loads"] + f["stores"]
    out = {}
    pointees: Dict[int, Dict[int, Dict]] = defaultdict(dict)
    # Only an index applied to the *loaded* pointer says anything about the element size; an
    # index on the materialised address of a word-sized variable belongs to some neighbour.
    stride = stride_seen.get(kind, 0) or (stride_seen.get("derived0", 0) if kind == "pointer" and size <= 8 else 0)

    def merge(off: int, f: Dict, into: Optional[Dict[int, Dict]] = None) -> None:
        tbl = out if into is None else into
        g = tbl.get(off)
        if g is None:
            tbl[off] = dict(f, widths=dict(f["widths"]))
            return
        g["width"] = max(g["width"], f["width"])
        for w, n in f["widths"].items():
            g["widths"][w] = g["widths"].get(w, 0) + n
        g["signed"] = g["signed"] or f["signed"]
        g["float"] = g["float"] or f["float"]
        g["loads"] += f["loads"]
        g["stores"] += f["stores"]
        g["fops"] += f["fops"]
        g["float"] = g["fops"] * 2 > g["loads"] + g["stores"]

    for key, f in fields.items():
        if isinstance(key[0], tuple):  # ("field", kind, off), pointee_off
            (_, k, poff), off = key
            if k == kind:
                pointees[poff][off] = f
            elif kind == "pointer" and size <= 8 and k == "object" and poff == 0 and off >= 0:
                # the pointer was loaded from its materialised address; what follows is the element
                merge(off, f)
        elif key[0] == kind or (key[0] == "object" and key[1] == 0):
            if key[1] < 0 or (kind == "object" and size and key[1] >= size):
                continue  # indexed neighbour or array stride, not a field of this object
            if kind == "pointer" and size <= 8 and key[0] == "object":
                continue  # the load of the pointer variable itself, not an element field
            merge(key[1], f)
    if os.environ.get("FZGX_DEBUG"):
        print("DEBUG", symbol, size, kind, sorted((str(k), f["width"], f["loads"], f["stores"]) for k, f in fields.items()))
    if stride and out:
        # Constant-indexed accesses (unrolled loops) land past the stride; fold them onto the
        # element only if that agrees with the fields already seen. A width clash means the
        # index step belonged to something else, so the stride is dropped.
        folded: Dict[int, Dict] = {o: dict(f, widths=dict(f["widths"])) for o, f in out.items() if o < stride}
        ok = all(o + (f["width"] or 1) <= stride for o, f in folded.items())
        for o, f in sorted(out.items()):
            if o < stride or not ok:
                continue
            t = o % stride
            w = f["width"] or 1
            for eo, ef in folded.items():
                ew = ef["width"] or 1
                if eo < t + w and t < eo + ew and (eo != t or ew != w):
                    ok = False
            if ok:
                merge(t, f, folded)
        if ok:
            out = folded
        else:
            stride = 0
    return {"symbol": symbol, "kind": kind, "fields": dict(sorted(out.items())), "users": users, "shapes": dict(kinds),
            "stride": stride, "indexed": {w: dict(e) for w, e in sorted(indexed.items())},
            "pointees": {poff: {o: f for o, f in sorted(fl.items()) if o >= 0}
                         for poff, fl in pointees.items() if sum(x["loads"] + x["stores"] for x in fl.values()) >= 3}}


def indexed_array(p: Project, module: str, sd, info: Dict[str, object]) -> Optional[str]:
    """`extern T name[N];` for an object the code indexes by register at one element width, when
    every constant-offset access agrees with that element (a struct view would invent padding).
    A word array whose every retail element is a relocation to a string is a string table."""
    idx = info.get("indexed") or {}
    if len(idx) != 1 or info["kind"] != "object" or info.get("pointees") or sd.name.startswith("jumptable_"):
        return None
    (w, e), = idx.items()
    if sd.size <= w or sd.size % w or info.get("stride", 0) not in (0, w):
        return None
    fields = info["fields"]
    if any(off % w or set(f["widths"]) != {w} for off, f in fields.items()):
        return None
    signed = e["signed"] or any(f.get("signed") for f in fields.values())
    fops = e["fops"] + sum(f["fops"] for f in fields.values())
    accesses = e["n"] + sum(f["loads"] + f["stores"] for f in fields.values())
    ctype = {1: "u8", 2: "s16" if signed else "u16", 4: "f32" if fops * 2 > accesses else "u32", 8: "f64"}[w]
    if w == 4 and ctype == "u32" and sd.section != ".bss":
        from .dataimport import payload
        try:
            _, relocs = payload(p, sd)
        except ValueError:
            relocs = []
        targets = [p.find_symbol(r["symbol"], r["module"]) for r in relocs if not r["addend"]]
        if (len(targets) == sd.size // 4 and len({r["offset"] for r in relocs}) == len(targets)
                and all(t is not None and t.attrs.get("data") == "string" for t in targets)):
            ctype = "const char *"
    return f"extern {ctype}{'' if ctype.endswith('*') else ' '}{sd.name}[0x{sd.size // w:X}];"


def typedef_names(p, module: str) -> Dict[str, Dict[str, str]]:
    """Chosen typedef names per symbol: {symbol: {"self"|"target"|"at_<hex>": Name}}.
    Headers are generated, so names live here (config/<version>/<module>/typedefs.json)."""
    path = p.module_config_dir(module) / "typedefs.json"
    return json.loads(path.read_text()) if path.exists() else {}


def field_names(p, module: str) -> Dict[str, Dict[str, str]]:
    """Chosen member names of generated records: {typedef name: {"<hex offset>": name}}
    (config/<version>/<module>/field_names.json)."""
    path = p.module_config_dir(module) / "field_names.json"
    return json.loads(path.read_text()) if path.exists() else {}


def name_fields(text: str, names: Dict[str, Dict[str, str]]) -> str:
    """The generated text with the `unk_<offset>` members of the records in `names` renamed."""
    def record(m):
        chosen = names.get(m.group(2)) or {}
        return re.sub(r"\bunk_([0-9A-F]+)(?=[;\[])", lambda f: chosen.get(f.group(1), f.group(0)), m.group(1)) + m.group(2) + ";"
    return re.sub(r"^(typedef struct \{\n(?:    .*\n)*\} )(\w+);", record, text, flags=re.M)


def used_names() -> set:
    """Every name the sources use. A comment, an `extern` declaration and the #define/#undef of the name
    itself are no use: an object nobody uses gets no block in the generated headers."""
    root = Path(__file__).resolve().parent.parent.parent
    used = set()
    for f in [*(root / "src").rglob("*.*"), *(root / "include").rglob("*.*")]:
        if f.suffix in (".c", ".h", ".inc", ".s", ".S"):
            text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", f.read_text(errors="replace"), flags=re.S)
            text = re.sub(r"^[ \t]*extern\b([^;(){}]*?)\b\w+[ \t]*((?:\[[^\];]*\][ \t]*)*;)", r"\1 \2", text, flags=re.M)
            text = re.sub(r"^[ \t]*#[ \t]*(?:define|undef)[ \t]+\w+", " ", text, flags=re.M)
            used |= set(re.findall(r"[A-Za-z_]\w*", text))
    return used


def _tname(names: Dict[str, Dict[str, str]], symbol: str, role: str, default: str) -> str:
    return (names.get(symbol) or {}).get(role) or default


def _fold(fields: Dict[int, Dict], lo: int, size: int, count: int) -> Dict[int, Dict]:
    """Fields of one element of an array of `count` `size`-byte records at offset `lo`."""
    elem: Dict[int, Dict] = {}
    for off, f in sorted(fields.items()):
        if not lo <= off < lo + size * count:
            continue
        t = (off - lo) % size
        g = elem.get(t)
        if g is None:
            elem[t] = dict(f, widths=dict(f.get("widths") or {}))
            continue
        g["width"] = max(g["width"], f["width"])
        for w, n in (f.get("widths") or {}).items():
            g["widths"][w] = g["widths"].get(w, 0) + n
        g["signed"] = g.get("signed") or f.get("signed")
        for k in ("loads", "stores", "fops"):
            g[k] = g.get(k, 0) + f.get(k, 0)
        g["float"] = g["fops"] * 2 > g["loads"] + g["stores"]
    return elem


def _union_fields(a: Optional[Dict[int, Dict]], b: Dict[int, Dict]) -> Dict[int, Dict]:
    """Fields of one record seen through two pointers: the union, access counts added at shared offsets."""
    if not a:
        return b
    out = {o: dict(f, widths=dict(f.get("widths") or {})) for o, f in a.items()}
    for o, f in b.items():
        if o not in out:
            out[o] = f
            continue
        g = out[o]
        g["width"] = max(g["width"], f["width"])
        for w, n in (f.get("widths") or {}).items():
            g["widths"][w] = g["widths"].get(w, 0) + n
        g["signed"] = g.get("signed") or f.get("signed")
        for k in ("loads", "stores", "fops"):
            g[k] = g.get(k, 0) + f.get(k, 0)
        g["float"] = g["fops"] * 2 > g["loads"] + g["stores"]
    return dict(sorted(out.items()))


def array_shapes(names: Dict[str, Dict], symbol: str, tname: str, info: Dict[str, object], ptr_types=None):
    """Array shapes recorded in typedefs.json, which the access analysis cannot recover (it folds
    every index into a field offset). `"array": {"size": S, "dims": [..]}` declares the symbol itself
    an array of S-byte records; `"arrays": {"<hex offset>": {"size": S, "dims": [..]}}` declares member
    arrays (no dims: one nested record, `"elem_<hex>"` names its typedef).
    Returns (element typedef texts, fields with the member arrays, symbol dims or None).
    ptr_types (offset -> pointee typedef) types the pointer fields of a symbol-array element."""
    from math import prod
    spec = names.get(symbol) or {}
    fields = info["fields"]
    if spec.get("array"):
        a = spec["array"]
        elem = field_types(names, symbol, _fold(fields, 0, a["size"], prod(a["dims"])))  # "fields": element offsets
        ptrs = {o: t for o, t in (ptr_types or {}).items() if o < a["size"]}
        return [typedef(info, tname, elem, ptrs, a["size"])], {}, a["dims"]
    pre: List[str] = []
    for key, a in sorted((spec.get("arrays") or {}).items(), key=lambda kv: int(kv[0], 16)):
        lo, n = int(key, 16), prod(a.get("dims", []))  # no dims: one nested record member
        elem = field_types(names, symbol, _fold(fields, lo, a["size"], n), key=f"fields_{key}")  # "fields_<hex offset>": element offsets
        f0 = elem.get(0)
        if len(elem) == 1 and f0 and f0["width"] == a["size"] and len(f0["widths"]) == 1 and a["size"] in (1, 2, 4, 8):
            # one field filling the record: an array of scalars
            ename = {1: "u8", 2: "s16" if f0.get("signed") else "u16", 4: "f32" if f0["float"] else "u32", 8: "f64"}[a["size"]]
        else:
            ename = _tname(names, symbol, f"elem_{lo:X}", f"{tname}_Elem{lo:X}")
            pre.append(typedef(info, ename, elem, None, a["size"]))
        fields = {o: f for o, f in fields.items() if not lo <= o < lo + a["size"] * n}
        fields[lo] = {"elem": ename, "dims": a.get("dims", []), "width": a["size"] * n}
    return pre, fields, None


CTYPE_WIDTH = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "uintptr_t": 4, "f32": 4, "u64": 8, "s64": 8, "f64": 8,
               "Vec3": 12, "S16Vec3": 6, "GXColor": 4}  # Vec3: game/vec3.h, GXColor: dolphin/gx/GXStruct.h, included by a header that declares one


# hand-owned types a typedefs.json `"type"` may name -> the header that defines them
OWNED_HEADERS = {"GXTexObj": "dolphin/gx/GXTexObj.h",
                 "BackgroundState": "game/main_rel/background_state.h",
                 "ForceEffectWheel": "game/main_rel/force_effect.h",
                 "FontState": "game/main_rel/font_types.h",
                 "EffectHandler": "game/effect.h",
                 "ColiTestFn": "game/main_rel/coli_test.h",
                 "RelModule": "game/rel_module.h",
                 "NameEntryPage": "game/name_entry.h",
                 "NameEntryWork": "game/name_entry.h",
                 "BackgroundHandlers": "game/main_rel/background_tables.h",
                 "ColchgSelect": "game/car_colchg/car_colchg_types.h",
                 "ColchgSubmode": "game/car_colchg/car_colchg_types.h",
                 "EditWindow": "game/customize/editor_types.h",
                 "EmblemEntry": "game/customize/emblem_types.h",
                 "PPCamera": "game/pilotpoint/pilotpoint_types.h",
                 "PPExchange": "game/pilotpoint/pilotpoint_types.h",
                 "PPPilotModels": "game/pilotpoint/pilotpoint_types.h",
                 "AxCourseRecord": "game/main_rel/ax_course_record.h",
                 "FaceListEntry": "game/main_rel/face_types.h",
                 "PPRect": "game/pilotpoint/pilotpoint_types.h",
                 "Perspective": "game/main_rel/prog_b_types.h",
                 "SelScene": "game/sel/sel_types.h",
                 "StartGateState": "game/main_rel/bg_common_types.h",
                 "StoryModeEntry": "game/story/story_mode_types.h",
                 "Tool": "game/customize/toolkit_types.h",
                 "Toolkit": "game/customize/toolkit_types.h",
                 "WinningTimeline": "game/winning/winning_types.h",
                 "TaskManager": "rel/main_rel/task_types.h", "LoadSlot": "game/load_handle.h",
                 "GamePad": "game/pad.h", "SoundStreams": "game/sound_streams.h", "RaceSelect": "game/race_select.h",
                 "PadPortAxes": "game/pad_state.h", "PadControl": "game/pad_state.h", "LightDef": "game/light.h", "LightPair": "game/light.h", "RenderView": "game/render_view.h", "DriverPose": "game/driver_pose.h", "EffectObject": "game/effect.h", "HudSource": "game/hud_source.h", "FogChannel": "game/fog_channel.h", "PeekZNode": "game/spot_light.h", "CourseFlag": "game/main_rel/course_work.h", "CourseFile": "game/course_data.h", "CourseCellState": "game/course_data.h",
                 "McFile": "game/card_file.h", "BgForCamera": "game/bg_for_camera.h",
                 "SaveData": "game/save_data.h", "SaveRaceSelect": "game/save_data.h", "StickPoint": "game/save_data.h", "StickRange": "game/save_data.h",
                 "PadConfig": "game/save_data.h", "GameProgress": "game/game_progress.h",
                 "ProgressExtra": "game/game_progress.h",
                 "RaceResult": "game/race_result.h", "RaceState": "game/race_state.h", "TicketMessage": "game/race_result.h", "GridSlot": "game/race_result.h", "MachineRecord": "game/machine_record.h", "ReplayState": "game/replay_state.h", "MachineParameterTable": "game/machine_parameters.h",
                 "AvModelArchive": "dol/av_model_archive.h", "AvModel": "dol/av_model.h",
                 "BackgroundQuad": "game/main_rel/sprites.h",
                 "MachineParts": "game/main_rel/parts.h", "CustomizeStockParts": "game/main_rel/parts.h", "CarPart": "game/main_rel/parts.h",
                 "ScreenImageFormat": "game/main_rel/screen_effect_images.h", "ScreenEffectImages": "game/main_rel/screen_effect_images.h",
                 "CarMapCell": "game/car_map.h", "CourseFogState": "game/fog_state.h", "CameraManager": "game/game_camera.h", "CameraState": "game/game_camera.h", "GameCamera": "game/game_camera.h", "LiveCamera": "game/game_camera.h", "LiveCameraKey": "game/game_camera.h",
                 "Car": "game/main_rel/car_types.h",
                 "EmbProjection": "game/emb_projection.h",
                 "EmbProjectionView": "game/emb_projection.h",
                 "FontDrawPacket": "font.h",
                 "FontInfo": "game/font_info.h",
                 "Frustum": "game/scene_work.h",
                 "MemcardFileMenu": "game/memcard_menu.h",
                 "MotaKey": "game/motion_list.h",
                 "PartInfo": "game/part_info.h",
                 "Rob": "game/rob.h",
                 "StoryProgress": "game/story_progress.h",
                 "f32": "types.h",
                 "uintptr_t": "types.h",
                 "AvLine": "game/main_rel/avline_types.h",
                 "AvLineState": "game/main_rel/avline_types.h",
                 "BgBigWater": "game/main_rel/bg_cas_b_types.h",
                 "BgWinStrings": "game/main_rel/bg_win_types.h",
                 "BurnerPool": "game/main_rel/burner_types.h",
                 "BurnerType": "game/main_rel/burner_types.h",
                 "CarTest": "game/main_rel/car_test_types.h",
                 "CmdCodePad": "game/main_rel/bg_win_b_types.h",
                 "CpuSlot": "game/main_rel/enemy_ctrl_types.h",
                 "CustomMemcardAsync": "game/main_rel/custom_memcard_types.h",
                 "FontBounds": "game/main_rel/font_types.h",
                 "FontViewer": "game/main_rel/font_types.h",
                 "FrontThunderOffset": "game/main_rel/effect_types.h",
                 "GameResultView": "game/main_rel/bg_win_c_types.h",
                 "GhostHeader": "game/main_rel/ghost_types.h", "GhostFrame": "game/main_rel/ghost_types.h",
                 "ObjPutState": "game/main_rel/objput_types.h",
                 "ObjPutTexMtxState": "game/main_rel/objput_types.h",
                 "PrintEntry": "game/main_rel/print_types.h",
                 "ProgScan": "game/main_rel/prog_types.h",
                 "RobMotionQueue": "game/main_rel/rob_types.h",
                 "StcoliEntry": "game/main_rel/stcoli_types.h",
                 "CamEase": "game/camera_ease.h",
                 "CustomizePanel": "game/customize/customize_types.h",
                 "CustomizeShopItem": "game/customize/customize_types.h",
                 "Sprite": "game/main_rel/sprite_object.h",
                 "StoryChapter": "game/story/story_mode_types.h",
                 "StoryContext": "game/story/story_mode_types.h",
                 "StoryTrigger": "game/story/story_mode_types.h"}


def _include_shared_types(out: List[str]) -> List[str]:
    """A header whose declared field types name Vec3 includes game/vec3.h after its globals include;
    one that declares a GXColor field or symbol includes dolphin/gx/GXStruct.h."""
    if any(re.search(r"^\s*(?:Vec3|S16Vec3) unk_", text, re.M) for text in out) and '#include "game/vec3.h"' not in out:
        at = next(i for i, line in enumerate(out) if line.startswith('#include "types.h"'))
        out.insert(at + 1, '#include "game/vec3.h"')
    for ctype, header in OWNED_HEADERS.items():
        if any(re.search(r"^\s*extern " + ctype + r" \*?\w", text, re.M) for text in out) and f'#include "{header}"' not in out:
            at = next(i for i, line in enumerate(out) if line.startswith('#include "types.h"'))
            out.insert(at + 1, f'#include "{header}"')
    if any(re.search(r"^\s*(?:extern )?GXColor \w", text, re.M) for text in out) and '#include "dolphin/gx/GXStruct.h"' not in out:
        at = next(i for i, line in enumerate(out) if line.startswith('#include "types.h"'))
        out.insert(at + 1, '#include "dolphin/gx/GXStruct.h"')
    # a global declared with its data-import record type (`extern Data_<sym> <sym>;`) includes the data header
    # that defines the record, so the module header and the definition agree on one type
    prefix = next((m.group(1) for line in out if (m := re.match(r'#include "(rel/\w+)/globals\.h"', line))), None)
    for sym in sorted({m for text in out for m in re.findall(r"^extern Data_(\w+) \1;", text, re.M)}):
        inc = f'#include "{prefix}/data/{sym}.h"'
        if prefix and inc not in out:
            at = next(i for i, line in enumerate(out) if line.startswith('#include "types.h"'))
            out.insert(at + 1, inc)
    return out


def _decl_width(ctype: str) -> int:
    """Size of a declarator spelling `T`, `T *` or `T *[8]` / `char[4]` (element size times dims)."""
    from math import prod
    base, _, rest = ctype.partition("[")
    dims = [int(d, 0) for d in ("[" + rest).replace("]", "").split("[")[1:]] if rest else []
    w = 4 if base.strip().endswith("*") else CTYPE_WIDTH[base.strip()]
    return w * prod(dims)


def field_types(names: Dict[str, Dict], symbol: str, fields: Dict[int, Dict], key: str = "fields") -> Dict[int, Dict]:
    """Field types recorded in typedefs.json, for what the access analysis cannot see: signedness of a
    field that is only stored or compared after a plain load, a flags word that some loops also read
    through narrower loads, a member slot table. `"fields": {"<hex offset>": "<C type>"}`, the type
    may carry dims (`"T *[8]"`); fields the declared width covers are dropped. `"target_fields"`
    does the same for the record a pointer global points to (its `"target"` typedef)."""
    spec = (names.get(symbol) or {}).get(key) or {}
    if not spec:
        return fields
    out = dict(fields)
    for key, ctype in spec.items():
        off, w = int(key, 16), _decl_width(ctype)
        for o in [o for o in out if off < o < off + w]:
            del out[o]
        f = out.get(off) or {"loads": 0, "stores": 0, "fops": 0, "float": False, "signed": False}
        out[off] = dict(f, width=w, widths={w: 1}, ctype=ctype)
    return dict(sorted(out.items()))


def symbol_type(names: Dict[str, Dict], symbol: str) -> Optional[str]:
    """`extern <T> symbol<dims>;` from typedefs.json `"type": "<C type>"` (dims allowed: `"char[4]"`),
    for a scalar or byte array whose type the analysis cannot see (a store-only s16, a 4-byte string)."""
    ctype = (names.get(symbol) or {}).get("type")
    if not ctype:
        return None
    base, br, rest = ctype.partition("[")
    base = base.strip()
    return f"extern {base}{'' if base.endswith('*') else ' '}{symbol}{br + rest if br else ''};"


def typedef(info: Dict[str, object], name: Optional[str] = None, fields: Optional[Dict[int, Dict]] = None,
            ptr_types: Optional[Dict[int, str]] = None, size: int = 0) -> str:
    """C typedef skeleton. ptr_types maps a field offset to the typedef name its pointer targets;
    size pads the object out to the symbol's size so arrays of it index correctly."""
    fields = fields if fields is not None else info["fields"]
    ptr_types = ptr_types or {}
    name = name or f"{info['symbol'].replace('lbl_', 'Struct_')}"
    lines = [f"typedef struct {{"]
    cur = 0
    for off in sorted(fields):
        f = fields[off]
        if off < cur:
            continue  # overlaps the previous field: keep the earlier, wider view
        if off > cur:
            lines.append(f"    u8 pad_{cur:X}[0x{off - cur:X}];")
        if f.get("ctype"):  # a declared field type (typedefs.json "fields")
            base, br, rest = f["ctype"].partition("[")
            base = base.strip()
            lines.append(f"    {base}{'' if base.endswith('*') else ' '}unk_{off:X}{br + rest if br else ''};  // {f['loads']} loads, {f['stores']} stores")
            cur = off + f["width"]
            continue
        if f.get("elem"):  # a member array (typedefs.json "arrays")
            lines.append(f"    {f['elem']} unk_{off:X}{''.join(f'[{d}]' for d in f['dims'])};")
            cur = off + f["width"]
            continue
        w = f["width"] or 4
        widths = f.get("widths") or {w: 1}
        if len(widths) > 1:
            narrow = min(widths)
            # two narrow fields read once as one wide word: keep the narrow view when the
            # neighbouring narrow slot is itself accessed
            if any(o == off + narrow for o in fields) or widths[narrow] >= widths.get(w, 0):
                w = narrow
        # MWCC (-align powerpc) aligns each field naturally; a misaligned access is an
        # unaligned load into a wider field or a packed byte run, so emit bytes instead.
        if off % w:
            w = 1
        ctype = {1: "u8", 2: "s16" if f.get("signed") else "u16", 4: "f32" if f["float"] else "u32", 8: "f64"}[w]
        if off in ptr_types and w == 4:
            ctype = f"{ptr_types[off]} *"
        lines.append(f"    {ctype}{'' if ctype.endswith('*') else ' '}unk_{off:X};  // {f['loads']} loads, {f['stores']} stores")
        cur = off + w
    if len(lines) == 1:
        lines.append("    u8 unk_0;  // no field accesses recovered")
    if size and cur < size:
        lines.append(f"    u8 pad_{cur:X}[0x{size - cur:X}];")
    lines.append(f"}} {name};")
    return "\n".join(lines)


def file_static(sd) -> bool:
    """scope:local in symbols.txt: a static object of one file, which no header can declare."""
    return sd is not None and sd.attrs.get("scope") == "local"


def header(p: Project, module: str, min_refs: int = 20, sections=(".data", ".bss", ".sdata", ".sbss"),
           force: Tuple[str, ...] = ()) -> str:
    """Generate a shared header for the most-referenced globals of a module. `force` adds blocks for
    the named globals even below min_refs (in-place block updates, see update_blocks)."""
    from collections import Counter
    syms = p.symbols(module)
    cnt = Counter()
    for fn in p.function_asm(module).values():
        for r in fn.refs:
            sd = syms.get(r)
            if sd and sd.kind == "object" and sd.section in sections:
                cnt[r] += 1
    guard = f"REL_{module.upper()}_GLOBALS_H"
    out = [f"#ifndef {guard}", f"#define {guard}", "", '#include "types.h"', "",
           f"// Generated by `fzgx headers --module {module}`: layouts recovered from every access in the",
           "// module's disassembly (matched or not). Field names are offsets until the librarian names them;",
           "// offsets and widths are facts, names are not. Regenerate rather than hand-edit padding.", ""]
    names = typedef_names(p, module)
    order = [(name, n) for name, n in cnt.most_common() if n >= min_refs]
    # a forced name that symbols.txt no longer defines (renamed or made local) has no block: update_blocks drops it
    order += [(name, cnt[name]) for name in force if name in syms and name not in {o[0] for o in order}]
    used = used_names()
    order = [o for o in order if o[0] in used and not (names.get(o[0]) or {}).get("omit") and not file_static(syms[o[0]])]  # typedefs.json "omit": a TU defines it
    for name, n in order:
        sd = syms[name]
        info = analyze(p, module, name)
        tname = _tname(names, name, "self", name.replace("lbl_", "Obj_"))
        out.append(f"// {name}: {sd.section} size 0x{sd.size:X}, referenced by {n} functions, shape {info['shapes']}")
        nfields = info["fields"]
        pointee0 = info.get("pointees", {}).get(0) or {}
        scalar_size = sd.size in (1, 2, 4, 8)  # a 7-byte object with no accesses is a string, not a u32
        scalar_size &= sd.attrs.get("data") != "string"  # nor is a 4-byte one dtk typed string
        array = symbol_type(names, name) or indexed_array(p, module, sd, info)
        if array:
            out.append(array)
        elif sd.size <= 8 and (info["kind"] == "pointer" or len(nfields) <= 1 and 0 in nfields or (not nfields and scalar_size)):
            elem = nfields if info["kind"] == "pointer" else pointee0
            if sd.size == 4 and elem and sum(x["loads"] + x["stores"] for x in elem.values()) >= 3:
                pt = _tname(names, name, "target", f"{tname}_Target")
                out.append(typedef(info, pt, field_types(names, name, elem, "target_fields"), None, info.get("stride", 0)))
                out.append(f"extern {pt} *{name};" + (f"  // array of 0x{info['stride']:X}-byte records" if info.get("stride") else ""))
            else:
                f = nfields.get(0, {"width": min(sd.size, 4) or 4, "float": False})
                w = f.get("width", 4) or 4
                ctype = {1: "u8", 2: "s16" if f.get("signed") else "u16", 4: "f32" if f.get("float") else "u32", 8: "f64"}.get(w, "u32")
                out.append(f"extern {ctype} {name};")
        elif not nfields and sd.size:
            # no field access recovered: an array, not a struct with an invented field; a
            # printable string is char for modules whose TUs opted in (typedefs.json)
            text = p.string_at(module, name) if names.get("__char_strings__") else None
            out.append(f"extern char {name}[0x{sd.size:X}];  // {text!r}" if text else f"extern u8 {name}[0x{sd.size:X}];")
        else:
            ptr_types = {}
            for poff, fl in sorted(info.get("pointees", {}).items()):
                if poff in nfields and fl:
                    pt = _tname(names, name, f"at_{poff:X}", f"{tname}_At{poff:X}")
                    member = field_names(p, module).get(tname, {}).get(f"{poff:X}", f"unk_{poff:X}")
                    out.append(f"// object reached through {name}.{member}")
                    out.append(typedef(info, pt, fl))
                    ptr_types[poff] = pt
            pre, fields, dims = array_shapes(names, name, tname, info, ptr_types)
            fields = field_types(names, name, fields)
            out.extend(pre)
            if dims:
                out.append(f"extern {tname} {name}{''.join(f'[{d}]' for d in dims)};")
            else:
                out.append(typedef(info, tname, fields, ptr_types, sd.size))
                out.append(f"extern {tname} {name};")
        out.append("")
    out.append(f"#endif  // {guard}")
    return name_fields("\n".join(_include_shared_types(out)) + "\n", field_names(p, module))


def oversize(p: Project, module: str, min_refs: int = 5) -> List[Dict[str, object]]:
    """Globals whose code accesses reach past the symbol's size: dtk under-sized the object.

    Each row lists the symbol, its size, the furthest access, and the symbols that follow within
    that reach, so the librarian can merge them in symbols.txt (a size correction, no code change).
    """
    from collections import Counter
    syms = p.symbols(module)
    ordered = sorted((s for s in syms.values() if s.kind == "object"), key=lambda s: (s.section, s.addr))
    cnt = Counter()
    for fn in p.function_asm(module).values():
        for r in fn.refs:
            if r in syms and syms[r].kind == "object":
                cnt[r] += 1
    rows = []
    for name, n in cnt.most_common():
        if n < min_refs:
            break
        sd = syms[name]
        info = analyze(p, module, name)
        # unclamped: re-derive the furthest object-shape offset
        far = 0
        for fn in p.function_asm(module).values():
            if name not in fn.refs:
                continue
        # cheap proxy: analyze() clamps, so recompute from raw fields via a second pass
        raw = _raw_object_offsets(p, module, name)
        if not raw:
            continue
        far = max(raw)
        if far + 4 > sd.size:
            following = [s for s in ordered if s.section == sd.section and sd.addr < s.addr < sd.addr + far + 4]
            rows.append({"symbol": name, "section": sd.section, "size": sd.size, "furthest_access": far,
                         "refs": n, "swallows": [f.name for f in following][:12], "n_swallowed": len(following)})
    return rows


def _raw_object_offsets(p: Project, module: str, symbol: str) -> List[int]:
    """Object-shape access offsets without size clamping (helper for oversize())."""
    offs = []
    for fn in p.function_asm(module).values():
        if symbol not in fn.refs:
            continue
        base = {}
        pending = set()
        for line in fn.asm:
            ins = _insn(line)
            m = re.match(rf"^lis r(\d+), {re.escape(symbol)}@ha", ins)
            if m:
                pending.add(f"r{m.group(1)}"); continue
            m = re.match(rf"^addi r(\d+), r(\d+), {re.escape(symbol)}@l", ins)
            if m and f"r{m.group(2)}" in pending:
                base[f"r{m.group(1)}"] = 0; continue
            m = re.match(r"^(addi|subi) r(\d+), r(\d+), (-?0x[0-9a-fA-F]+|-?\d+)$", ins)
            if m and f"r{m.group(3)}" in base:
                base[f"r{m.group(2)}"] = base[f"r{m.group(3)}"] + int(m.group(4), 0) * (-1 if m.group(1) == "subi" else 1); continue
            m = ACCESS_RE.match(ins)
            if m and m.group(7) in base:
                offs.append(int(m.group(6), 0) + base[m.group(7)])
            d = DEF_RE.match(ins)
            if d and d.group(1) not in NO_DEF:
                base.pop(f"r{d.group(2)}", None); pending.discard(f"r{d.group(2)}")
    return offs


def selfcheck(header_text: str, include_path: str, names: Optional[Dict[str, Dict[str, str]]] = None) -> str:
    """C that fails to compile if any generated field is not at the offset its name (or its entry in
    `names`, see field_names) claims."""
    lines = ['#include "types.h"', f'#include "{include_path}"', "#define OFF(T, f) ((u32)&(((T *)0)->f))", ""]
    cur = None
    for line in header_text.splitlines():
        m = re.match(r"^typedef struct \{", line)
        if m:
            members = []
        m = re.match(r"^\} (\w+);", line)
        if m:
            chosen = {f: o for o, f in ((names or {}).get(m.group(1)) or {}).items()}
            fields = [(f, int(chosen.get(f) or f[4:], 16)) for f in members if f in chosen or re.fullmatch(r"unk_[0-9A-F]+", f)]
            for f, off in fields:
                lines.append(f"typedef char check_{m.group(1)}_{f}[OFF({m.group(1)}, {f}) == 0x{off:X} ? 1 : -1];")
            continue
        m = re.match(r"^\s+[\w ]+\*?\s*(\w+)(?:\[\d+\])*;", line)
        if m:
            members.append(m.group(1))
    return "\n".join(lines) + "\n"


def tu_header(p: Project, module: str, tu: str, min_refs: int = 2, force: Tuple[str, ...] = ()) -> str:
    """Per-file header: globals referenced by the TU's functions (>= min_refs) or living in its data block,
    excluding those already declared in the module's globals.h. Includes globals.h. `force` adds blocks
    for the named globals whatever the pick rule says (in-place block updates, see update_blocks)."""
    import json
    from collections import Counter
    tus = json.loads((p.module_config_dir(module) / "tus.json").read_text())["tus"]
    tu_info = next(t for t in tus if t["file"] == tu)
    stem = tu.rsplit(".", 1)[0]
    fns = set(tu_info["functions"])
    d_lo, d_hi = tu_info["data"]
    syms = p.symbols(module)
    idx = p.function_asm(module)
    shared = (Path(__file__).resolve().parent.parent.parent / "include" / p.module_src_prefix(module) / "globals.h")
    shared_text = shared.read_text() if shared.exists() else ""
    cnt = Counter()
    for f in fns:
        for r in idx[f].refs:
            sd = syms.get(r)
            if sd and sd.kind == "object" and sd.section in (".data", ".bss", ".sdata", ".sbss"):
                cnt[r] += 1
    picks = []
    omitted = {k for k, v in typedef_names(p, module).items() if isinstance(v, dict) and v.get("omit")}
    omitted |= set(syms) - used_names()
    omitted |= {name for name, sd in syms.items() if file_static(sd)}
    for name, n in cnt.most_common():
        sd = syms[name]
        own = sd.section == ".data" and d_lo <= sd.addr < d_hi
        if name in omitted:
            continue
        if (n >= min_refs or own) and not re.search(rf"\b{re.escape(name)}\s*(?:\[[^\]]*\]\s*)*;", shared_text):
            picks.append((name, n, own))
    for name in force:
        if name not in syms:  # renamed or made local since the header was written: update_blocks drops its block
            continue
        if name not in {pk[0] for pk in picks} and name not in omitted:
            sd = syms[name]
            picks.append((name, cnt[name], sd.section == ".data" and d_lo <= sd.addr < d_hi))
    guard = f"REL_{module.upper()}_{stem.upper()}_H"
    out = [f"#ifndef {guard}", f"#define {guard}", "", '#include "types.h"', f'#include "{p.module_src_prefix(module)}/globals.h"', "",
           f"// Generated by `fzgx headers --module {module} --tu {tu}`: globals of {tu} (referenced by its",
           "// functions or living in its .data block), layouts recovered from every access in the module.", ""]
    names = typedef_names(p, module)
    for name, n, own in picks:
        sd = syms[name]
        info = analyze(p, module, name)
        tname = _tname(names, name, "self", name.replace("lbl_", "Obj_").replace("jumptable_", "Jt_"))
        out.append(f"// {name}: {sd.section} size 0x{sd.size:X}, {n} refs from {tu}{' (own data block)' if own else ''}")
        nfields = info["fields"]
        pointee0 = info.get("pointees", {}).get(0) or {}
        array = symbol_type(names, name) or indexed_array(p, module, sd, info)
        scalar_size = sd.size in (1, 2, 4, 8)  # a 3-byte object with no accesses is a string, not a u32
        scalar_size &= sd.attrs.get("data") != "string"  # nor is a 4-byte one dtk typed string
        if array:
            out.append(array)
        elif sd.size <= 8 and (info["kind"] == "pointer" or len(nfields) <= 1 and 0 in nfields or (not nfields and scalar_size)):
            elem = nfields if info["kind"] == "pointer" else pointee0
            if sd.size == 8 and info["kind"] == "pointer" and (names.get(name) or {}).get("pointer_record"):
                # typedefs.json "pointer_record": an 8-byte object whose first word points to a record
                # ("target_fields" types that record) and whose second word is unused
                pt = _tname(names, name, "at_0", f"{tname}_At0")
                out.append(typedef(info, pt, field_types(names, name, elem, "target_fields"), None, 0))
                word = {"width": 4, "float": False, "widths": {4: 1}, "loads": 0, "stores": 0}
                out.append(typedef(info, tname, {0: dict(word, loads=info["shapes"].get("object", 0)), 4: word}, {0: pt}, 8))
                out.append(f"extern {tname} {name};")
            elif sd.size == 4 and elem and sum(x["loads"] + x["stores"] for x in elem.values()) >= 3:
                pt = _tname(names, name, "target", f"{tname}_Target")
                out.append(typedef(info, pt, field_types(names, name, elem, "target_fields"), None, info.get("stride", 0)))
                out.append(f"extern {pt} *{name};" + (f"  // array of 0x{info['stride']:X}-byte records" if info.get("stride") else ""))
            else:
                f = nfields.get(0, {"width": min(sd.size, 4) or 4, "float": False})
                w = f.get("width", 4) or 4
                ctype = {1: "u8", 2: "s16" if f.get("signed") else "u16", 4: "f32" if f.get("float") else "u32", 8: "f64"}.get(w, "u32")
                # size > width would suggest an array, but matched code reads such symbols as
                # scalars far more often than it indexes them; the block that indexes is revised
                out.append(f"extern {ctype} {name};")
        elif not nfields and sd.size:
            # strings are char only for TUs opted in (typedefs.json "__char_strings__"): the
            # switch breaks blocks that declared the string u8, so it is made per TU, when the
            # TU is being taken to a whole-unit compile and its blocks get revised
            opt = set(names.get("__char_strings__", []))
            text = p.string_at(module, name) if own and tu.rsplit(".", 1)[0] in opt else None
            out.append(f"extern char {name}[0x{sd.size:X}];  // {text!r}" if text else f"extern u8 {name}[0x{sd.size:X}];")
        else:
            ptr_types, shared = {}, {}
            for poff, fl in sorted(info.get("pointees", {}).items()):
                if poff in nfields:
                    pt = _tname(names, name, f"at_{poff:X}", f"{tname}_At{poff:X}")
                    shared[pt] = _union_fields(shared.get(pt), fl)  # offsets typedefs.json names alike share one record
                    ptr_types[poff] = pt
            for pt, fl in shared.items():
                out.append(typedef(info, pt, field_types(names, name, fl, f"fields_{pt}")))  # "fields_<record name>": declared field types
            pre, fields, dims = array_shapes(names, name, tname, info, ptr_types)
            fields = field_types(names, name, fields)
            out.extend(pre)
            if dims:
                out.append(f"extern {tname} {name}{''.join(f'[{d}]' for d in dims)};")
            else:
                out.append(typedef(info, tname, fields, ptr_types, sd.size))
                out.append(f"extern {tname} {name};")
        out.append("")
    out.append(f"#endif  // {guard}")
    return name_fields("\n".join(_include_shared_types(out)) + "\n", field_names(p, module))


TYPEDEF_END_RE = re.compile(r"^\} (\w+);$")


def _module_typedef_names(header_dir: Path, exclude: Path) -> Dict[str, int]:
    """Typedef names (`} Name;`) defined by the module's other headers, with their counts."""
    seen: Dict[str, int] = {}
    for h in sorted(header_dir.glob("*.h")):
        if h.resolve() == exclude.resolve():
            continue
        for line in h.read_text().splitlines():
            m = TYPEDEF_END_RE.match(line)
            if m:
                seen[m.group(1)] = seen.get(m.group(1), 0) + 1
    return seen


def guard_typedefs(text: str, guarded) -> str:
    """Wrap each `typedef struct {...} Name;` whose Name is in `guarded` in
    `#ifndef FZGX_TYPEDEF_Name` guards, so per-TU headers that repeat one record can be co-included."""
    lines = text.split("\n")
    out: List[str] = []
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.startswith("typedef struct {") and not (out and out[-1].startswith("#define FZGX_TYPEDEF_")):
            j = i
            while j < len(lines) and not TYPEDEF_END_RE.match(lines[j]):
                j += 1
            m = TYPEDEF_END_RE.match(lines[j]) if j < len(lines) else None
            if m and m.group(1) in guarded:
                out += [f"#ifndef FZGX_TYPEDEF_{m.group(1)}", f"#define FZGX_TYPEDEF_{m.group(1)}"]
                out += lines[i:j + 1] + ["#endif"]
                i = j + 1
                continue
        out.append(line)
        i += 1
    return "\n".join(out)


def _blocks(text: str) -> Dict[str, Tuple[int, int]]:
    """Symbol blocks of a generated header: `// NAME: <section> size ...` up to the next blank line.
    Returns {NAME: (first line, end line exclusive)}."""
    lines = text.split("\n")
    out: Dict[str, Tuple[int, int]] = {}
    for i, line in enumerate(lines):
        m = re.match(r"^// (\w+): (?:\.\w+ size 0x|not declared here|no longer in symbols)", line)
        if m:
            j = i
            while j < len(lines) and lines[j] != "":
                j += 1
            out[m.group(1)] = (i, j)
    return out


def _named_typedefs(block: List[str], header: Path) -> List[str]:
    """The typedefs of a block (with their FZGX_TYPEDEF guards) whose names another file under src/ or
    include/ still uses: a renamed or TU-local symbol loses its extern, not the record types its
    sources were written against."""
    groups, i = [], 0
    while i < len(block):
        j = i + 2 if block[i].startswith("#ifndef FZGX_TYPEDEF_") else i
        if j < len(block) and block[j].startswith("typedef struct {"):
            k = j
            while k < len(block) and not TYPEDEF_END_RE.match(block[k]):
                k += 1
            if k < len(block):
                end = k + 2 if i != j and k + 1 < len(block) and block[k + 1] == "#endif" else k + 1
                groups.append((TYPEDEF_END_RE.match(block[k]).group(1), block[i:end]))
                i = end
                continue
        i += 1
    if not groups:
        return []
    names = {n for n, _ in groups}
    used = set()
    root = Path(__file__).resolve().parent.parent.parent
    for f in [*(root / "src").rglob("*.[ch]"), *(root / "include").rglob("*.h")]:
        if f.resolve() == (root / header).resolve():
            continue
        text = f.read_text(errors="replace")
        used |= {n for n in names - used if re.search(rf"\b{n}\b", text) and not re.search(rf"^\}} {n};", text, re.M)}
    while True:  # a kept record keeps the records its fields point to
        text = "\n".join(line for n, g in groups if n in used for line in g)
        more = {n for n in names - used if re.search(rf"\b{n}\b", text)}
        if not more:
            return [line for n, g in groups if n in used for line in g]
        used |= more


def _drop_uncommented(lines: List[str], sym: str) -> None:
    """Remove a declaration of `sym` that lost its `// sym:` comment line, with the unguarded typedef in front of it
    when nothing else in the header names that type. Without this update_blocks would declare `sym` twice."""
    at = next((i for i, line in enumerate(lines) if re.match(rf"extern [^;()]*\b{sym}\b[^;()]*;", line)), None)
    if at is None:
        return
    m = TYPEDEF_END_RE.match(lines[at - 1]); start = at
    if m and not any(re.search(rf"\b{m.group(1)}\b", line) for i, line in enumerate(lines) if i not in (at - 1, at)):
        start = max(i for i in range(at) if lines[i].startswith("typedef "))
    del lines[start:at + (2 if lines[at + 1:at + 2] == [""] else 1)]


def update_blocks(p, module: str, tu: Optional[str], symbols, min_refs: int = 20) -> str:
    """Regenerate only the blocks of `symbols` inside the committed header, in place: every other line
    stays as committed (hand-owned edits and older generator output alike). A typedef the old block
    guarded, or that another header of the module also defines, keeps FZGX_TYPEDEF guards. A symbol
    the header does not declare yet is appended before the closing #endif. Returns the new text."""
    out = Path("include") / p.module_src_prefix(module) / (f"{tu.rsplit('.', 1)[0]}.h" if tu else "globals.h")
    old = out.read_text()
    new = tu_header(p, module, tu, force=tuple(symbols)) if tu else header(p, module, min_refs, force=tuple(symbols))
    new_lines, new_blocks = new.split("\n"), _blocks(new)
    lines = old.split("\n")
    others = _module_typedef_names(out.parent, out)
    syms = p.symbols(module)
    for sym in symbols:
        if sym not in new_blocks:  # omitted in typedefs.json or no longer a symbol: the header no longer declares it
            old_blocks = _blocks(chr(10).join(lines))
            if sym in old_blocks:
                oa, ob = old_blocks[sym]
                kept = _named_typedefs(lines[oa:ob], out) if sym not in syms or file_static(syms[sym]) else []
                lines[oa:ob + 1] = ([f"// {sym}: not declared here; its types stay for the sources that name them"]
                                    + kept + [""]) if kept else []
            continue
        a, b = new_blocks[sym]
        block = "\n".join(new_lines[a:b])
        old_blocks = _blocks("\n".join(lines))
        if sym in old_blocks:
            oa, ob = old_blocks[sym]
            was = {m.group(1) for m in re.finditer(r"^#define FZGX_TYPEDEF_(\w+)$", "\n".join(lines[oa:ob]), re.M)}
        else:
            was = set()
        block = guard_typedefs(block, was | set(others))
        if sym in old_blocks:
            lines[oa:ob] = block.split("\n")
        else:
            _drop_uncommented(lines, sym)
            end = max(i for i, line in enumerate(lines) if line.startswith("#endif  // "))
            lines[end:end] = block.split("\n") + [""]
    return "\n".join(_include_shared_types(lines))


def write_header(p, module: str, tu: Optional[str] = None, min_refs: int = 20, only=None) -> str:
    """Generate one header (globals.h or the TU's), write it, and prove every field offset under
    MWCC. Returns "" on success or the self-check failure text. `only` (symbol names) regenerates
    just those blocks in place (update_blocks)."""
    import subprocess
    if tu and not (Path('include') / p.module_src_prefix(module) / 'globals.h').exists():
        error = write_header(p, module, min_refs=min_refs)
        if error:
            return error
    out = Path("include") / p.module_src_prefix(module) / (f"{tu.rsplit('.', 1)[0]}.h" if tu else "globals.h")
    if only:
        text = update_blocks(p, module, tu, only, min_refs)
    else:
        text = tu_header(p, module, tu) if tu else header(p, module, min_refs)
        text = guard_typedefs(text, _module_typedef_names(out.parent, out) if out.parent.exists() else {})
    out.parent.mkdir(parents=True, exist_ok=True)
    previous = out.read_bytes() if out.exists() else None
    out.write_text(text)
    chk = Path(".fzgx") / "header_selfcheck.c"
    chk.write_text(selfcheck(text, f"{p.module_src_prefix(module)}/{out.name}", field_names(p, module)))
    cp = subprocess.run(["build/tools/wibo", "build/compilers/GC/1.3.2/mwcceppc.exe", "-nodefaults", "-proc", "gekko",
                         "-i", "include", "-I-", "-i", "include", "-c", str(chk), "-o", str(chk.with_suffix(".o"))], text=True, capture_output=True)
    if cp.returncode != 0:
        if previous is None:
            out.unlink()
        else:
            out.write_bytes(previous)
        return (cp.stdout + cp.stderr)[-3000:] or "self-check failed"
    return ""


def regenerate_module(p, module: str, min_refs: int = 20) -> Dict[str, str]:
    """globals.h plus every TU header of the module; returns {header: failure} for any that failed."""
    failures: Dict[str, str] = {}
    if (Path("include") / p.module_src_prefix(module) / "globals.h").exists():
        err = write_header(p, module, None, min_refs)
        if err:
            failures["globals.h"] = err
    tus_path = p.module_config_dir(module) / "tus.json"
    if tus_path.exists():
        for t in json.loads(tus_path.read_text())["tus"]:
            # A TU whose types are written by hand has no generated header any more: do not bring it back.
            if not (Path("include") / p.module_src_prefix(module) / f"{t['file'].rsplit('.', 1)[0]}.h").exists():
                continue
            err = write_header(p, module, t["file"])
            if err:
                failures[t["file"]] = err
    return failures


def u64_pairs(p, module: str):
    """Adjacent 4-byte data symbols retail's code moves as a register pair (r3:r4 from a
    u64-returning call, rN:rN+1 loads): one 8-byte object dtk split in two. Returns
    [(low, high, sightings, other_refs_to_high)]."""
    import re as _re
    syms = p.symbols(module)
    idx = p.function_asm(module)
    pairs = {}
    users_hi = {}
    for fn in idx.values():
        lines = [ln.split(": ", 1)[1] for ln in fn.asm if ": " in ln]
        for i, ln in enumerate(lines):
            m1 = _re.match(r"(stw|lwz) r(\d+), (\w+)(?:\+0x[0-9a-fA-F]+)?@(sda21|l)\b", ln)
            if not m1:
                continue
            for j in range(i + 1, min(i + 4, len(lines))):
                m2 = _re.match(r"(stw|lwz) r(\d+), (\w+)@(sda21|l)\b", lines[j])
                if not m2 or m2.group(1) != m1.group(1) or int(m2.group(2)) != int(m1.group(2)) + 1:
                    continue
                a, b = syms.get(m1.group(3)), syms.get(m2.group(3))
                if a and b and a.kind == "object" and b.kind == "object" and a.size == 4 and b.size == 4 \
                        and b.addr == a.addr + 4 and a.section == b.section:
                    pairs[(a.name, b.name)] = pairs.get((a.name, b.name), 0) + 1
    for (a, b), n in list(pairs.items()):
        users = [fn.symbol.name for fn in idx.values() if b in fn.refs]
        users_hi[(a, b)] = len(users)
    return [(a, b, n, users_hi[(a, b)]) for (a, b), n in sorted(pairs.items())]


def merge_u64(p, module: str, dry_run: bool = False):
    """Merge each u64 pair into the low symbol (size 8, data:8byte) and drop the high one, when
    every reference to the high symbol is the pair and no source names it. Re-splits and relinks
    under the build lock; restores symbols.txt if the tree no longer hashes."""
    import re as _re, shutil
    from . import oracle
    from .project import ROOT
    rows = u64_pairs(p, module)
    path = p.module_config_dir(module) / "symbols.txt"
    text = path.read_text()
    merged, skipped = [], []
    src_text = "\n".join(f.read_text() for f in (ROOT / "src").rglob("*.c"))
    hdr_text = "\n".join(f.read_text() for f in (ROOT / "include").rglob("*.h"))
    for a, b, n, users in rows:
        if _re.search(rf"\b{_re.escape(b)}\b", src_text) or _re.search(rf"\b{_re.escape(b)}\b", hdr_text):
            skipped.append((a, b, "named in src/ or include/")); continue
        ma = _re.search(rf"^{_re.escape(a)} = [^\n]*$", text, _re.M); mb = _re.search(rf"^{_re.escape(b)} = [^\n]*\n", text, _re.M)
        if not ma or not mb:
            skipped.append((a, b, "not in symbols.txt")); continue
        line = ma.group(0)
        line = _re.sub(r"size:0x4\b", "size:0x8", line)
        line = _re.sub(r"data:4byte", "data:8byte", line) if "data:" in line else line + " data:8byte"
        line = _re.sub(r"align:4\b", "align:8", line)
        text = text.replace(ma.group(0), line, 1).replace(mb.group(0), "", 1)
        merged.append((a, b))
    out = {"module": module, "pairs": rows, "merged": merged, "skipped": skipped, "ok": True}
    if dry_run or not merged:
        return out
    backup = path.with_suffix(".txt.bak")
    shutil.copy(path, backup)
    path.write_text(text)
    p._symbols.pop(module, None)
    with oracle.build_lock():
        cp = oracle.configure(p)
        ok = cp.returncode == 0 and oracle.relink(p).returncode == 0
        if not ok:
            shutil.copy(backup, path); p._symbols.pop(module, None)
            oracle.configure(p); oracle.relink(p)
    backup.unlink(missing_ok=True)
    out["ok"] = ok
    if not ok:
        out["error"] = "the tree no longer hashed with the merged symbols; symbols.txt restored"
    return out
