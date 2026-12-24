#!/usr/bin/env python3
"""Shiftable-build check: does code or data still work when everything in front of it moves?

Usage: python3 -P tools/consolidate/shiftable.py [--list] [--self-test]

Links the DOL and every REL of the configured version a second time, into build/<VERSION>/shift/, with a
padding object in front of every object, so each object moves by its own distance. Then it compares the two
links. The source, the objects and the normal outputs are only read. Findings:

  unexplained  a word differs, but no relocation accounts for the new value
  address      a word or a lis pair without a relocation still holds an address in the DOL's old image
  small-data   an r13/r2 access without a relocation that no longer reaches the same object
  overrun      a relocation, or an access through a relocated register, that leaves the object it names
  absolute     a linker-script constant that lies inside the DOL's image
  table        a REL's relocation table or prolog/epilog entry that did not move with its target
  alignment    a buffer passed to a DMA, cache or texture call that is 32-byte aligned only by its position

--self-test plants one fault of every kind but "unexplained" in copies of objects (the normal bytes stay the same)
and fails unless each is found. The register checks see only addresses that a function forms itself, not indexed ones or
pointers in memory.
"""
import argparse
import bisect
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

PADS = {".init": 36, ".text": 36, ".rodata": 36, ".data": 36, ".bss": 36,
        ".sdata": 12, ".sbss": 12, ".sdata2": 12, ".sbss2": 12}
ADDR32, LO, HI, HA, REL24, REL14, SDA21 = 1, 4, 5, 6, 10, 11, 109
# The start and size of each section, written by the linker for __init_data.
LINKER_TABLES = "_rom_copy_info+", "_bss_init_info+"
# Pixels and samples, where a word in the address range is no address.
NOT_ADDRESSES = {"boot_picture_image", "snd_wave_table"}
# Findings that a byte-identical source cannot fix. They are printed and do not fail the check.
# snd_wave_table: its file's .rodata starts at 0x80092C38, so an aligned(32) table moves everything behind it.
RETAIL = {("alignment", "main", "ARQPostRequest(main:snd_wave_table+0x0)")}
# Calls whose buffer the hardware needs on a 32-byte boundary, and the argument register that holds it.
DMA = {"DCInvalidateRange": 3, "DCFlushRange": 3, "DCStoreRange": 3, "DCFlushRangeNoSync": 3, "DVDLowRead": 3,
       "DVDLowReadDiskID": 3, "DVDReadAbsAsyncPrio": 4, "DVDReadAbsAsyncForBS": 4, "DVDReadDiskID": 4,
       "DVDReadAsyncPrio": 4, "DVDReadPrio": 4, "av_file_read": 4, "load_read": 4, "load_read_async": 4, "av_file_read_async": 4, "EXIDma": 4,
       "AIInitDMA": 3, "ARStartDMA": 4, "ARQPostRequest": 7, "CARDReadAsync": 4, "CARDRead": 4,
       "CARDWriteAsync": 4, "CARDWrite": 4, "GXCopyTex": 3, "GXCopyDisp": 3, "GXInitTexObj": 4,
       "GXInitTexObjData": 4, "GXInitFifoBase": 4, "GXBeginDisplayList": 3, "GXCallDisplayList": 3}


def s16(v):
    return (v & 0xFFFF ^ 0x8000) - 0x8000


class Elf:
    def __init__(self, path):
        d = self.data = Path(path).read_bytes()
        off, = struct.unpack_from(">I", d, 0x20)
        num, stri = struct.unpack_from(">HH", d, 0x30)
        self.sh = [struct.unpack_from(">10I", d, off + 40 * i) for i in range(num)]
        self.names = [self.string(self.sh[stri][4], s[0]) for s in self.sh]
        self.syms = []
        for s in self.sh:
            if s[1] == 2:
                strs = self.sh[s[6]][4]
                self.syms = [(self.string(strs, n), v, z, i & 15, i >> 4, x) for n, v, z, i, _, x in
                             struct.iter_unpack(">IIIBBH", d[s[4]:s[4] + s[5]])]

    def string(self, base, off):
        return self.data[base + off:self.data.index(b"\0", base + off)].decode("latin1")

    def bytes_of(self, i):
        s = self.sh[i]
        return b"" if s[1] == 8 else self.data[s[4]:s[4] + s[5]]

    def relocs(self):
        """(file offset, target section, offset, type, symbol index, addend)"""
        for s in self.sh:
            if s[1] == 4:
                for at in range(s[4], s[4] + s[5], 12):
                    o, info, a = struct.unpack_from(">IIi", self.data, at)
                    yield at, s[7], o, info & 0xFF, info >> 8, a


def link_edges(text):
    """{output: (inputs, variables)} of the final link edges of build.ninja."""
    out = {}
    text = re.sub(r"\$\n\s*", "", text)
    for m in re.finditer(r"^build (\S+\.(?:elf|plf))(?: \|[^:\n]*)?: link ([^|\n]*).*\n((?:  .*\n)*)", text, re.M):
        out[m[1]] = m[2].split(), dict(re.findall(r"^  (\w+) = (.*)$", re.sub(r" -map \S+", "", m[3]), re.M))
    out["ldflags"] = re.search(r"^ldflags = (.*)$", text, re.M)[1]
    out["mw_version"] = re.search(r"^mw_version = (.*)$", text, re.M)[1]
    for rule in ("link", "as", "makerel"):
        out[rule] = re.search(rf"^rule {rule}\n  command = (.*)$", text, re.M)[1].split()
    out["names"] = re.search(r"^  names = (.*)$", text, re.M)[1]
    return out


def run(cmd):
    r = subprocess.run([str(c) for c in cmd], capture_output=True, text=True, timeout=300)
    if r.returncode:
        sys.exit(f"{' '.join(map(str, cmd))[:300]}\n{(r.stdout + r.stderr)[-3000:]}")


class Module:
    """One target in both links. Addresses are (section name, offset); DOL offsets are absolute."""

    def __init__(self, name, old, new):
        self.name, self.old, self.new = name, Elf(old), Elf(new)
        placed = [[s for s in e.syms if s[3] <= 2 and 0 < s[5] < 0xFF00 and (s[3] or s[0])
                   and s[3] != 3] for e in (self.old, self.new)]
        pads = sorted((self.new.names[s[5]], s[1], s[1] + PADS[self.new.names[s[5]]])
                      for s in placed[1] if s[0].startswith("shift_pad_"))
        now = [s for s in placed[1] if not s[0].startswith("shift_pad_")]
        if [s[0] for s in placed[0]] != [s[0] for s in now]:
            sys.exit(f"{name}: the two links do not hold the same symbols")
        starts = defaultdict(list)
        for sec, _, end in pads:
            starts[sec].append(end)
        # segment (section, k): what lies behind pad k
        shift, low = {}, {}
        for a, b in zip(placed[0], now):
            sec = self.new.names[b[5]]
            key = sec, bisect.bisect_right(starts[sec], b[1])
            if shift.setdefault(key, b[1] - a[1]) != b[1] - a[1]:
                sys.exit(f"{name}: {a[0]} did not move with its object")
            low[key] = min(low.get(key, a[1]), a[1])
        self.segs = defaultdict(list)   # section -> [(old start, old end, shift)]
        for sec in {k[0] for k in shift}:
            i = self.old.names.index(sec)
            keys = sorted(k for k in shift if k[0] == sec)
            ends = [low[k] for k in keys[1:]] + [self.old.sh[i][3] + self.old.sh[i][5]]
            begin = [self.old.sh[i][3]] + [low[k] for k in keys[1:]]
            self.segs[sec] = [(b, e, shift[k]) for k, b, e in zip(keys, begin, ends)]
        self.labels = defaultdict(list)
        for s in placed[0]:
            if not s[0].startswith("..."):
                self.labels[self.old.names[s[5]]].append((s[1], s[0]))
        for v in self.labels.values():
            v.sort()
        self.symbols = placed[0]

    def seg(self, sec, at):
        segs = self.segs.get(sec, [])
        k = bisect.bisect_right(segs, (at, 1 << 40, 0)) - 1
        return segs[k] if k >= 0 and at <= segs[k][1] else None

    def back(self, sec, at):
        """old offset of a new offset, or None inside padding"""
        for b, e, d in self.segs.get(sec, []):
            if b + d <= at < e + d:
                return at - d
        return None

    def section_of(self, at):
        for sec, segs in self.segs.items():
            if segs[0][0] <= at < segs[-1][1]:
                return sec
        return None

    def label(self, sec, at):
        v = self.labels.get(sec, [])
        k = bisect.bisect_right(v, (at, "\x7f")) - 1
        return f"{v[k][1]}+0x{at - v[k][0]:X}" if k >= 0 else f"{sec}:0x{at:X}"

    def word(self, elf, sec, at):
        i = elf.names.index(sec)
        return struct.unpack_from(">I", elf.data, elf.sh[i][4] + at - elf.sh[i][3])[0]


def object_relocs(mod, objects):
    """Relocations of a target from its objects, {(section, old offset): (type, new S, addend, name)}, and the
    alignment that each object symbol asks for, {(section, old offset): alignment}."""
    elf = mod.new
    groups, cur = [], None
    globs = {}
    for s in elf.syms:
        if s[3] == 4:
            cur = defaultdict(list)
            groups.append((s[0], cur))
        elif s[4]:
            globs.setdefault(s[0], s)
        elif cur is not None and 0 < s[5] < 0xFF00:
            cur[s[0], elf.names[s[5]]].append(s[1])
    by_file = defaultdict(list)
    for name, g in groups:
        by_file[name].append(g)
    out, aligned = {}, {}
    for path in objects:
        o = Elf(path)
        note = o.bytes_of(o.names.index(".comment")) if ".comment" in o.names else b""
        file = next((s[0] for s in o.syms if s[3] == 4), None)
        g = by_file[file].pop(0) if by_file.get(file) else {}
        seen, where = Counter(), {}
        for i, s in enumerate(o.syms):
            if s[4]:
                if s[0] in globs:
                    where[i] = globs[s[0]][1]
            elif 0 < s[5] < 0xFF00 and s[3] != 3:
                key = s[0], o.names[s[5]]
                if seen[key] < len(g.get(key, ())):
                    where[i] = g[key][seen[key]]
                seen[key] += 1
        spans = defaultdict(list)
        for i, s in enumerate(o.syms):
            if i in where and 0 < s[5] < 0xFF00 and len(note) >= 0x34 + 8 * i:
                key = o.names[s[5]], mod.back(o.names[s[5]], where[i])
                aligned[key] = max(aligned.get(key, 0), struct.unpack_from(">I", note, 0x2C + 8 * i)[0])
            if 0 < s[5] < 0xFF00 and s[3] in (0, 1, 2):
                spans[s[5]].append((s[1], where.get(i, -1)))
        for v in spans.values():
            v.sort()

        def place(sec, at):
            v = spans.get(sec, [])
            k = bisect.bisect_right(v, (at, 1 << 40)) - 1
            return v[k][1] + at - v[k][0] if k >= 0 and v[k][1] >= 0 else None
        for _, sec, off, kind, sym, add in o.relocs():
            if not kind or not o.sh[sec][2] & 2:
                continue
            align = 0 if kind in (ADDR32, REL24, REL14) else off & 3
            site, s = place(sec, off - align), o.syms[sym]
            target = place(s[5], s[1]) if s[3] == 3 else where.get(sym)
            if site is None or target is None:
                continue
            old = mod.back(o.names[sec], site)
            if old is not None:
                out[o.names[sec], old] = kind, target, add, s[0]
    return out, aligned


def plf_relocs(mod):
    elf = mod.new
    out = {}
    for _, sec, off, kind, sym, add in elf.relocs():
        if not kind or not elf.sh[sec][2] & 2:
            continue
        s = elf.syms[sym]
        old = mod.back(elf.names[sec], off if kind in (ADDR32, REL24, REL14) else off & ~3)
        if old is not None:
            out[elf.names[sec], old] = kind, s, add, s[0]
    return out


class Rel:
    def __init__(self, path):
        d = Path(path).read_bytes()
        h = struct.unpack_from(">12I", d)
        self.id = h[0]
        self.pro = d[0x30:0x33]
        imp, size = struct.unpack_from(">II", d, 0x28)
        self.entry = struct.unpack_from(">III", d, 0x34)
        self.relocs = []
        for i in range(imp, imp + size, 8):
            module, at = struct.unpack_from(">II", d, i)
            where = off = 0
            while True:
                step, kind, tsec, add = struct.unpack_from(">HBBI", d, at)
                at += 8
                off += step
                if kind == 203:
                    break
                if kind == 202:
                    where, off = tsec, 0
                elif kind != 201:
                    self.relocs.append((where, off, kind, module, tsec, add))


# Extended opcodes (primary opcode 31) that write rA, and those that write no general register.
LOGICAL = {24, 26, 28, 60, 124, 284, 316, 412, 444, 476, 536, 792, 824, 922, 954}
NO_RESULT = {150, 151, 183, 215, 247, 407, 439, 661, 662, 663, 695, 725, 727, 759, 918, 983, 0, 32, 4,
            54, 86, 246, 278, 470, 982, 1014, 467, 144}


class Checker:
    def __init__(self, modules, constants):
        self.found = []
        self.dol = modules[0]
        self.owner = {}
        for m in modules:
            for s in m.symbols:
                if s[4]:
                    self.owner.setdefault(s[0], (m, m.old.names[s[5]], s[1]))
        self.abs = [{s[0]: s[1] for s in e.syms if s[5] == 0xFFF1 and s[3] != 4} for e in (self.dol.old, self.dol.new)]
        self.low = self.dol.old.sh[1][3]
        self.high = self.abs[0]["__ArenaLo"]
        for name, value in constants:
            if self.low <= value < self.high:
                self.add("absolute", self.dol, name, f"0x{value:08X} is inside the image")
        self.tables = {(a[k], b[k]) for a, b in zip(self.dol.old.sh, self.dol.new.sh) for k in (3, 5)}
        self.bases = [{13: a["_SDA_BASE_"], 2: a["_SDA2_BASE_"], 0: 0} for a in self.abs]

    def add(self, kind, mod, where, text):
        self.found.append((kind, mod.name, where, text))

    def target(self, mod, sym, value, add):
        """(module, section, old S, old T) of a relocation whose symbol has this new value"""
        if sym[5] == 0xFFF1:
            return None
        if sym[5] == 0:
            hit = self.owner.get(sym[0])
            return hit and (*hit, hit[2] + add)
        sec = mod.new.names[sym[5]]
        old = mod.back(sec, value)
        return None if old is None else (mod, sec, old, old + add)

    def inside(self, t):
        seg = t[0].seg(t[1], t[2])
        return seg[0] <= t[3] < seg[1]

    def field(self, kind, word, site, value, base):
        if kind == ADDR32:
            return word == value & 0xFFFFFFFF
        if kind == REL24:
            return (word & 0x3FFFFFC ^ 0x2000000) - 0x2000000 == value - site
        if kind == REL14:
            return s16(word & 0xFFFC) == value - site
        if kind == SDA21:
            reg = word >> 16 & 31
            return reg in base and base[reg] + s16(word) == value
        half = {LO: value, HI: value >> 16, HA: value + 0x8000 >> 16}[kind]
        return word & 0xFFFF == half & 0xFFFF

    def words(self, mod, relocs, dol):
        bases = self.bases
        for sec, segs in mod.segs.items():
            i = mod.old.names.index(sec)
            if mod.old.sh[i][1] == 8:
                continue
            code = mod.old.sh[i][2] & 4
            for lo, hi, shift in segs:
                for at in range(lo + 3 & ~3, hi - 3, 4):
                    a, b = mod.word(mod.old, sec, at), mod.word(mod.new, sec, at + shift)
                    r = relocs.get((sec, at))
                    if r:
                        kind, s, add, name = r
                        if not dol:
                            continue
                        t = s
                        if name in self.abs[1] and self.abs[1][name] == s:
                            old = self.abs[0][name] + add
                        else:
                            tsec = next((n for n, v in mod.segs.items()
                                         if v[0][0] + v[0][2] <= s <= v[-1][1] + v[-1][2]), None)
                            back = tsec and mod.back(tsec, s)
                            if back is None and s >= mod.new.sh[1][3] and s < self.abs[1]["__ArenaLo"]:
                                self.add("unexplained", mod, mod.label(sec, at), f"target {name} has no place")
                                continue
                            old = (s if back is None else back) + add
                        if not (self.field(kind, a, at, old, bases[0])
                                and self.field(kind, b, at + shift, t + add, bases[1])):
                            self.add("unexplained", mod, mod.label(sec, at),
                                     f"{a:08X} -> {b:08X}, relocation {kind} to {name}+0x{add:X}")
                    elif a != b:
                        if not (dol and (a, b) in self.tables and mod.label(sec, at).startswith(LINKER_TABLES)):
                            self.add("unexplained", mod, mod.label(sec, at), f"{a:08X} -> {b:08X}, no relocation")
                    elif not code and self.low <= a < self.high:
                        where = mod.label(sec, at)
                        if where.split("+")[0] not in NOT_ADDRESSES:
                            self.hidden(mod, where, a)

    def hidden(self, mod, where, value):
        sec = self.dol.section_of(value)
        if value & 3 and sec in (".init", ".text"):
            return
        self.add("address", mod, where, f"0x{value:08X} = {self.dol.label(sec, value) if sec else 'outside'}")

    def small_data(self, mod, sec, at, w):
        old, new = (b[w >> 16 & 31] + s16(w) for b in self.bases)
        tsec = self.dol.section_of(old)
        seg = tsec and self.dol.seg(tsec, old)
        if not seg or new - old != seg[2]:
            self.add("small-data", mod, mod.label(sec, at), f"r{w >> 16 & 31}{s16(w):+#x} without a relocation")

    def registers(self, mod, relocs, resolve):
        """Follow relocated bases and constants through the registers of every function."""
        known, self.current = {k: resolve(r) for k, r in relocs.items()}, mod
        labels = defaultdict(set)   # addresses that data points at: the targets of a bctr
        for (sec, at), t in known.items():
            if not mod.old.sh[mod.old.names.index(sec)][2] & 4:
                if t and not self.inside(t):
                    self.leave(mod, sec, at, t)
                if t and t[0] is mod:
                    labels[t[1]].add(t[3])
        for sec in mod.segs:
            i = mod.old.names.index(sec)
            if not mod.old.sh[i][2] & 4:
                continue
            base, body = mod.old.sh[i][3], mod.old.bytes_of(i)
            words = [w for w, in struct.iter_unpack(">I", body[:len(body) & ~3])]
            cuts = sorted({base, base + 4 * len(words),
                           *(s[1] for s in mod.symbols if s[3] == 2 and mod.old.names[s[5]] == sec)})
            for lo, hi in zip(cuts, cuts[1:]):
                self.function(mod, sec, lo, hi, words[(lo - base) // 4:(hi - base) // 4], relocs, known,
                              [x for x in labels[sec] if lo < x < hi and not x & 3])

    def function(self, mod, sec, lo, hi, words, relocs, known, labels):
        ends, leaders = {}, {lo, *labels}
        for k, w in enumerate(words):
            at, op = lo + 4 * k, w >> 26
            if op not in (16, 18, 19) or w & 1:
                continue
            to = []
            if op == 18:
                if (sec, at) not in relocs:
                    to = [at + (w & 0x3FFFFFC ^ 0x2000000) - 0x2000000]
            elif op == 16:
                to = [at + s16(w & 0xFFFC)]
            elif w >> 1 & 0x3FF == 528:
                to = labels
            elif w >> 1 & 0x3FF != 16:
                continue
            if op != 18 and w >> 21 & 20 != 20:
                to = [*to, at + 4]
            ends[at] = to = [x for x in to if lo <= x < hi]
            leaders.update(to, [at + 4])
        start = {lo: {13: ("base",), 2: ("base",)}}
        work = [lo]
        while work:
            at = work.pop()
            regs = dict(start[at])
            while at < hi:
                self.step(regs, mod, sec, at, words[(at - lo) // 4], relocs, known, False)
                if at in ends:
                    after = ends[at]
                    break
                at += 4
                if at in leaders:
                    after = [at] if at < hi else []
                    break
            else:
                after = []
            for to in after:
                if to not in start:
                    start[to] = dict(regs)
                else:
                    both = {k: v for k, v in start[to].items() if regs.get(k) == v}
                    if both == start[to]:
                        continue
                    start[to] = both
                work.append(to)
        for at, regs in start.items():
            while at < hi:
                self.step(regs, mod, sec, at, words[(at - lo) // 4], relocs, known, True)
                at += 4
                if at - 4 in ends or at in leaders:
                    break

    def step(self, regs, mod, sec, at, w, relocs, known, report):
        op, d, a, imm = w >> 26, w >> 21 & 31, w >> 16 & 31, s16(w)
        r = relocs.get((sec, at))
        if op in (16, 18, 19) and w & 1:
            buffer = r and regs.get(DMA.get(r[3]))
            if report and buffer and buffer[0] == "ptr":
                self.alignment(mod, sec, at, r[3], buffer[1])
            for x in (0, *range(3, 13)):
                regs.pop(x, None)
        if r:
            t = known[sec, at]
            if report and t and not self.inside(t):
                self.leave(mod, sec, at, t)
            if op == 14 and t:
                regs[d] = "ptr", t
            elif op in (14, 15) or 32 <= op <= 35 or 40 <= op <= 43:
                regs.pop(d, None)
                self.constant(regs, d, op, known, t)
            elif op == 24:
                regs.pop(a, None)
            return
        have = regs.get(a) if a else None
        value = place = None
        if op == 15 and a == 0:
            regs[d] = "imm", (imm & 0xFFFF) << 16
        elif op == 14 and have:
            if have[0] == "imm":
                value = have[1] + imm & 0xFFFFFFFF
                regs.pop(d, None)
            elif have[0] == "ptr":
                regs[d] = "ptr", (*have[1][:3], have[1][3] + imm)
            else:
                if report:
                    self.small_data(mod, sec, at, w)
                regs.pop(d, None)
        elif op == 24 and w & 0xFFFF:
            have = regs.get(d)
            if have and have[0] == "imm":
                value = have[1] | w & 0xFFFF
            regs.pop(a, None)
        elif 32 <= op <= 55:
            if have and have[0] == "imm":
                value = have[1] + imm & 0xFFFFFFFF
            elif have and have[0] == "base":
                if report:
                    self.small_data(mod, sec, at, w)
            elif have:
                place = (*have[1][:3], have[1][3] + imm)
                if report and not self.inside(place):
                    self.leave(mod, sec, at, place)
            if op & 1 and op != 47:
                regs.pop(a, None)
            if 32 <= op <= 35 or 40 <= op <= 43:
                regs.pop(d, None)
                self.constant(regs, d, op, known, place)
            if op == 46:
                for x in range(d, 32):
                    regs.pop(x, None)
        elif op == 24 or op == 31 and w >> 1 & 0x3FF == 444 and d == w >> 11 & 31:
            if d in regs:
                regs[a] = regs[d]
            else:
                regs.pop(a, None)
        elif op == 31:
            xo = w >> 1 & 0x3FF
            if xo in LOGICAL:
                regs.pop(a, None)
            elif xo not in NO_RESULT:
                regs.pop(d, None)
        elif op in (20, 21, 23, 25, 26, 27, 28, 29):
            regs.pop(a, None)
        elif op in (7, 8, 12, 13, 14, 15):
            regs.pop(d, None)
        if report and value is not None and self.low <= value < self.high:
            self.hidden(mod, mod.label(sec, at), value)

    def constant(self, regs, reg, op, known, t):
        """lwz of a constant pointer: the register holds what the pointer is relocated to"""
        if op == 32 and t and t[0] is self.current and t[1] in (".rodata", ".sdata2") and known.get(t[1::2]):
            regs[reg] = "ptr", known[t[1::2]]

    def alignment(self, mod, sec, at, call, t):
        if t[1] in (".init", ".text"):
            return
        labels = t[0].labels[t[1]]
        start = labels[bisect.bisect_right(labels, (t[3], "\x7f")) - 1][0]
        if not t[3] & 31 and (t[3] - start & 31 or self.aligned[t[0].name].get((t[1], start), 0) < 32):
            self.add("alignment", mod, mod.label(sec, at), f"{call}({t[0].name}:{t[0].label(t[1], t[3])})")

    def leave(self, mod, sec, at, t):
        self.add("overrun", mod, mod.label(sec, at),
                 f"{t[0].label(t[1], t[2])} {t[3] - t[2]:+#x} -> {t[0].name}:{t[0].label(t[1], t[3])}")

    def rel_tables(self, mod, old, new):
        ids = self.ids
        names = mod.old.names

        def moved(m, sec, at):
            seg = m.seg(sec, at)
            return set() if seg is None else {at + d for b, e, d in m.segs[sec] if b <= at <= e}
        if old.id != new.id or old.pro != new.pro:
            self.add("table", mod, "header", "module id or prolog/epilog section changed")
        for i, (a, b) in enumerate(zip(old.entry, new.entry)):
            if old.pro[i] and b not in moved(mod, names[old.pro[i]], a):
                self.add("table", mod, ("prolog", "epilog", "unresolved")[i], f"0x{a:X} -> 0x{b:X}")
        now = {(r[0], r[1]): r for r in new.relocs}
        for where, off, kind, module, tsec, add in old.relocs:
            sec, m = names[where], ids[module]
            exact = off if kind in (ADDR32, REL24, REL14) else off & ~3
            seg = mod.seg(sec, exact)
            if exact == seg[1]:
                seg = mod.segs[sec][mod.segs[sec].index(seg) + 1]
            r = now.pop((where, off + seg[2]), None)
            if module:
                want = moved(m, m.old.names[tsec], add)
            else:
                want = moved(m, m.section_of(add) or ".bss", add) or {add}
            if r is None or r[2:5] != (kind, module, tsec) or r[5] not in want:
                self.add("table", mod, mod.label(sec, exact), f"relocation {kind} to {m.name} 0x{add:X} became {r}")
        for r in now.values():
            self.add("table", mod, f"new offset 0x{r[1]:X}", f"extra relocation {r[2:]}")


def pad_source(path, index, sections):
    text = []
    for sec in sections:
        kind = "nobits" if "bss" in sec else "progbits"
        flags = "ax" if sec in (".init", ".text") else "a" if sec == ".rodata" else "aw"
        name = f"shift_pad_{sec[1:]}_{index}"
        text.append(f'.section {sec},"{flags}",@{kind}\n.global {name}\n.type {name},@object\n'
                    f".size {name},{PADS[sec]}\n.balign 4\n{name}: .space {PADS[sec]}\n")
    path.write_text("".join(text))


def plant(edges, links, out):
    """Hide addresses in copies of objects: each patched word holds what the normal link puts there."""
    dol = Elf(links["main"])
    value = {s[0]: s[1] for s in dol.syms if s[4]}
    text = range(dol.sh[2][3], dol.sh[2][3] + dol.sh[2][5])
    todo = {"data", "sda", "other", "align", "code"}

    def patch(name):
        inputs = edges[links[name]][0]
        for n, path in enumerate(inputs):
            o = Elf(path)
            new, before, last, gone = bytearray(o.data), set(todo), None, set()
            for at, sec, off, kind, sym, add in o.relocs():
                s, where = o.syms[sym], o.sh[sec][4] + off
                target = value.get(s[0]) if s[4] and s[5] == 0 else None
                if name == "main" and target is not None:
                    if kind == ADDR32 and o.names[sec] == ".data" and target in text:
                        near = next((i for i, x in enumerate(o.syms) if x[4] and x[5] == 0 and i != sym
                                     and value.get(x[0]) in text and abs(value[x[0]] - target) > 0x8000), None)
                        if "data" in todo:
                            todo.remove("data")
                            struct.pack_into(">I", new, where, target + add)
                            gone.add(at)
                        elif "other" in todo and near:
                            todo.remove("other")
                            struct.pack_into(">IIi", new, at, off, near << 8 | kind, target + add - value[o.syms[near][0]])
                    elif kind == SDA21 and "sda" in todo and dol.sh[8][3] <= target < dol.sh[10][3]:
                        todo.remove("sda")
                        word, = struct.unpack_from(">I", new, where & ~3)
                        disp = target + add - value["_SDA_BASE_"] & 0xFFFF
                        struct.pack_into(">I", new, where & ~3, word & 0xFFE00000 | 13 << 16 | disp)
                        gone.add(at)
                elif name != "main" and "code" in todo and target is not None and kind == LO and last and last[1:] == (sym, add):
                    if new[where - 2] >> 2 == 14:
                        todo.remove("code")
                        struct.pack_into(">H", new, last[0][1], target + add + 0x8000 >> 16)
                        struct.pack_into(">H", new, where, target + add & 0xFFFF)
                        gone |= {at, last[0][0]}
                last = ((at, where), sym, add) if kind == HA else last
            for i, s in enumerate(o.syms):
                if s[0] == "BB2" and "align" in todo:
                    todo.remove("align")
                    struct.pack_into(">I", new, o.sh[o.names.index(".comment")][4] + 0x2C + 8 * i, 4)
            for i, h in enumerate(o.sh):
                if h[1] == 4 and any(h[4] <= at < h[4] + h[5] for at in gone):
                    kept = b"".join(new[at:at + 12] for at in range(h[4], h[4] + h[5], 12) if at not in gone)
                    new[h[4]:h[4] + len(kept)] = kept
                    struct.pack_into(">I", new, struct.unpack_from(">I", new, 0x20)[0] + 40 * i + 20, len(kept))
            if todo != before:
                copy = out / name / f"planted{n}.o"
                copy.write_bytes(new)
                inputs[n] = str(copy)
                print(f"planted {', '.join(sorted(before - todo))} in a copy of {path}")
    patch("main")
    patch("main_rel")
    if todo:
        sys.exit(f"found no place to plant {todo}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list", action="store_true", help="print every finding, not 20 of each kind")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()
    edges = link_edges(Path("build.ninja").read_text())
    elf = next(k for k in edges if k.endswith("main.elf"))
    root = Path(elf).parent
    out = root / "shift"
    links = {"main": elf, **{Path(k).stem: k for k in edges if k.endswith(".plf")}}
    for name in links:
        (out / name).mkdir(parents=True, exist_ok=True)
    if args.self_test:
        plant(edges, links, out)
    pads, jobs = {}, []
    for name, target in list(links.items()):
        inputs, var = edges[target]
        order, names = [], []
        for i, obj in enumerate(inputs):
            o = Elf(obj)
            have = [n for n, s in zip(o.names, o.sh) if n in PADS and s[5]]
            src = out / name / f"pad{i}.s"
            pad_source(src, i, have)
            pads[src] = src.with_suffix(".o")
            order += [pads[src], obj]
            names += [f"shift_pad_{s[1:]}_{i}" for s in have]
        lcf = re.search(r"-lcf (\S+)", var["ldflags"])[1]
        mine = out / name / "ldscript.lcf"
        head, tail = Path(lcf).read_text().split("FORCEACTIVE\n{", 1)
        if args.self_test and name == "main":
            head = head.replace("__ArenaHi =", "shift_test = 0x80003200;\n    __ArenaHi =")
        mine.write_text(head + "FORCEACTIVE\n{\n" + "\n".join(names) + tail)
        (out / name / "link.rsp").write_text("\n".join(map(str, order)))
        flags = var["ldflags"].replace("$ldflags", edges["ldflags"]).replace(lcf, str(mine)).split()
        version = var.get("mw_version", edges["mw_version"])
        linker = [x.replace("$mw_version", version) for x in edges["link"][:edges["link"].index("$ldflags")]]
        dest = out / name / Path(target).name
        jobs.append([*linker, *flags, "-o", dest,
                     f"@{out / name / 'link.rsp'}"])
        if args.self_test and any("planted" in x for x in inputs):
            (out / name / "normal.rsp").write_text("\n".join(inputs))
            links[name] = str(out / name / f"normal{Path(target).suffix}")
            jobs.append([*linker, *var["ldflags"].replace("$ldflags", edges["ldflags"]).split(), "-o", links[name],
                         f"@{out / name / 'normal.rsp'}"])
            edges[links[name]] = inputs, var
    with ThreadPoolExecutor(2) as pool:
        list(pool.map(lambda p: run([edges["as"][0], "-mgekko", "-o", p[1], p[0]]), pads.items()))
        list(pool.map(run, jobs))
    order = re.findall(r"-n (\S+)", edges["names"])
    plfs = [out / n / (n + Path(links[n]).suffix) for n in order]
    config = re.search(r"^  config = (\S+)$", Path("build.ninja").read_text(), re.M)[1]
    run([edges["makerel"][0], "rel", "make", "-w", "-c", config, *edges["names"].split(), *plfs])
    modules = [Module(n, links[n], p) for n, p in zip(order, plfs)]
    lcf = (out / "main/ldscript.lcf").read_text()
    constants = [(n, int(v, 16)) for n, v in re.findall(r"^\s*(\w+) = (0x[0-9A-Fa-f]+);", lcf, re.M)]
    c = Checker(modules, constants)
    rels = {n: [Rel(d / n / f"{n}.rel") for d in (root, out)] for n in order[1:]}
    c.ids = {0: modules[0], **{rels[m.name][0].id: m for m in modules[1:]}}
    placed = {m.name: object_relocs(m, edges[links[m.name]][0]) for m in modules}
    c.aligned = {n: p[1] for n, p in placed.items()}
    for m in modules:
        dol = m is modules[0]
        relocs = placed[m.name][0] if dol else plf_relocs(m)
        c.words(m, relocs, dol)

        def resolve(r, m=m, dol=dol):
            kind, s, add, name = r
            if not dol:
                return c.target(m, s, s[1], add)
            sec = next((n for n, v in m.segs.items() if v[0][0] + v[0][2] <= s < v[-1][1] + v[-1][2]), None)
            old = sec and m.back(sec, s)
            return (m, sec, old, old + add) if old else None
        c.registers(m, relocs, resolve)
        if not dol:
            c.rel_tables(m, *rels[m.name])
        print(f"{m.name}: {sum(map(len, m.segs.values()))} pieces moved, {len(relocs)} relocations", flush=True)
    shown = Counter()
    for f in [f for f in c.found if (f[0], f[1], f[3]) in RETAIL]:
        c.found.remove(f)
        print("retail:", *f)
    for kind, mod, where, text in c.found:
        shown[kind] += 1
        if args.list or shown[kind] <= 20:
            print(f"{kind}: {mod} {where}: {text}")
    print(f"{len(c.found)} findings", dict(Counter(f[0] for f in c.found)))
    if args.self_test:
        a, b = Elf(elf), modules[0].old
        if any(a.bytes_of(i) != b.bytes_of(i) for i in range(1, len(a.sh)) if a.sh[i][2] & 2):
            sys.exit("self-test FAILED: the planted objects change the normal DOL")
        want = {("address", "main"), ("address", "main_rel"), ("small-data", "main"), ("overrun", "main"),
                ("alignment", "main"), ("absolute", "main"), ("table", "main_rel")}
        missed = want - {f[:2] for f in c.found}
        sys.exit(f"self-test FAILED, not found: {sorted(missed)}" if missed else print("self-test passed"))
    sys.exit(bool(c.found))


if __name__ == "__main__":
    main()
