#!/usr/bin/env python3
"""Place USA symbols (names, sizes, attributes) at their GFZJ01/GFZP01 addresses.

  python3 tools/consolidate/region_symbols.py --version GFZJ01 --module main_rel \\
      --range .data:43B8-5180 --range .bss:1148-17D0 [--apply]

The region symbols.txt files come from dtk analysis: they hold only the objects some
relocation points at, without sizes, and not the objects a merged USA unit defines inside
a cluster. configure.py places a unit's region split by names it shares with USA, so a
unit that owns a cluster in the region needs every object of that cluster, with a size,
at its region address. That address is not one delta per section: data tables grow
(extra language strings) and move later objects by other amounts.

How an object is placed:
  .data/.rodata  The retail section bytes of both versions are aligned word by word
                 (a word with a relocation compares as its relocation type and target
                 section). An object inside an equal block moves by that block's delta and
                 keeps its USA size; an object that starts in an equal block but runs into
                 a differing run is resized to the distance to the next object.
  .bss           No bytes exist. Region symbols that already carry a USA name are anchors;
                 an object between two anchors with the same delta moves by it. A span whose
                 anchors disagree is reported, never guessed.
  Every region symbol that carries a USA name inside the range must land exactly where
  this tool puts it (the check that the mapping is right); a disagreement stops --apply.
"""
import argparse, difflib, pathlib, re, struct, sys

LINE = re.compile(r'^(\S+) = (\.\w+):0x([0-9A-Fa-f]+);(.*)$')
SECNAMES = {1: '.text', 2: '.ctors', 3: '.dtors', 4: '.rodata', 5: '.data', 6: '.bss'}
USA = 'GFZE01'


class Rel:
    """Section bytes and relocation sites of one REL (enough for alignment)."""

    def __init__(self, path):
        d = pathlib.Path(path).read_bytes()
        v = struct.unpack('>16I', d[:0x40])
        self.secs = {}
        for i in range(v[3]):
            off, size = struct.unpack('>II', d[v[4] + 8 * i:v[4] + 8 * i + 8])
            if i in SECNAMES and size and SECNAMES[i] != '.bss':
                self.secs[i] = (off & ~3, size)
        self.d = d
        self.relocs = {i: {} for i in self.secs}
        for k in range(v[11] // 8):
            _, p = struct.unpack('>II', d[v[10] + 8 * k:v[10] + 8 * k + 8])
            sec = 0
            off = 0
            while True:
                o, t, s, _a = struct.unpack('>HBBI', d[p:p + 8])
                p += 8
                if t == 203:
                    break
                if t == 202:
                    sec, off = s, 0
                    continue
                off += o
                if sec in self.relocs and t not in (200, 201):
                    self.relocs[sec][off >> 2] = (t, s)

    def tokens(self, name):
        i = next(i for i, n in SECNAMES.items() if n == name)
        off, size = self.secs[i]
        out = []
        for w in range(size // 4):
            r = self.relocs[i].get(w)
            out.append(('R',) + r if r else self.d[off + 4 * w:off + 4 * w + 4])
        return out


def parse(path):
    lines = pathlib.Path(path).read_text().split('\n')
    ents = {}
    for i, l in enumerate(lines):
        m = LINE.match(l)
        if m:
            z = re.search(r'size:0x([0-9A-Fa-f]+)', m[4])
            ents.setdefault(m[1], (m[2], int(m[3], 16), int(z[1], 16) if z else 0, i, m[4]))
    return lines, ents


def word_map(usa, reg, sec, lo, hi, window=0x1000):
    """Blocks (usa_start, usa_end, delta) of equal words between USA [lo,hi) and the region."""
    a = usa.tokens(sec)[lo // 4:hi // 4]
    rt = reg.tokens(sec)
    b0 = max(0, lo // 4 - window // 4)
    b = rt[b0:hi // 4 + window // 4]
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return [(lo + 4 * m.a, lo + 4 * (m.a + m.size), 4 * (b0 + m.b) - 4 * (lo // 4 + m.a))
            for m in sm.get_matching_blocks() if m.size]


def place_content(objs, blocks, anchors, utokens):
    """{name: (region_addr, size, how)} for objects of a content section.

    An object whose words all sit in one equal block moves by that block's delta. One whose
    first and last words sit in blocks of different deltas grew by the difference. Anything
    else, or a placement outside the region addresses of the anchors around it, is unplaced."""
    pts = sorted(anchors.items())
    placed = {}
    for name, addr, size in objs:
        # zero words match anywhere in a run of padding: delimit the object by its first and
        # last word that is not zero
        words = [addr + 4 * k for k in range(size // 4) if utokens[(addr >> 2) + k] != bytes(4)]
        lo_w, hi_w = (words[0], words[-1]) if words else (addr, addr + max(size, 4) - 4)
        first = next((b for b in blocks if b[0] <= lo_w < b[1]), None)
        last = next((b for b in blocks if b[0] <= hi_w < b[1]), None)
        if first is None or last is None:
            placed[name] = (None, size, 'differs')
            continue
        raddr = addr + first[2]
        rsize = size + last[2] - first[2]
        before = [p for p in pts if p[0] <= addr]
        after = [p for p in pts if p[0] > addr]
        if (before and raddr < before[-1][1]) or (after and raddr + rsize > after[0][1]):
            placed[name] = (None, size, 'outside its anchors')
            continue
        same = first is last or first[2] == last[2]
        placed[name] = (raddr, rsize, 'exact' if same else 'resized %+d' % (rsize - size))
    return placed


def place_bss(objs, anchors):
    """Objects between two anchors with one delta move by it."""
    placed = {}
    pts = sorted(anchors.items())
    for name, addr, size in objs:
        hit = next((p for p in pts if p[0] == addr), None)
        if hit:
            placed[name] = (hit[1], size, 'anchor')
            continue
        lo = [p for p in pts if p[0] < addr]
        hi = [p for p in pts if p[0] > addr]
        if lo and hi and lo[-1][1] - lo[-1][0] == hi[0][1] - hi[0][0]:
            placed[name] = (addr + lo[-1][1] - lo[-1][0], size, 'delta')
        else:
            placed[name] = (None, size, 'ambiguous')
    return placed


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--version', required=True, choices=['GFZJ01', 'GFZP01'])
    ap.add_argument('--module', default='main_rel')
    ap.add_argument('--range', action='append', required=True, help='SECTION:LO-HI (USA hex addresses)')
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    cfgdir = lambda v: pathlib.Path('config', v) / ('' if a.module == 'main' else a.module)
    ulines, uents = parse(cfgdir(USA) / 'symbols.txt')
    rpath = cfgdir(a.version) / 'symbols.txt'
    rlines, rents = parse(rpath)
    urel = Rel(f'orig/{USA}/files/enemy_line/main.rel')
    rrel = Rel(f'orig/{a.version}/files/enemy_line/main.rel')
    edits, bad = [], False
    for spec in a.range:
        sec, rng = spec.split(':')
        lo, hi = (int(x, 16) for x in rng.split('-'))
        objs = sorted((n, e[1], e[2]) for n, e in uents.items() if e[0] == sec and lo <= e[1] < hi)
        anchors = {e[1]: rents[n][1] for n, e in uents.items()
                   if e[0] == sec and n in rents and rents[n][0] == sec}
        if sec == '.bss':
            placed = place_bss(objs, anchors)
        else:
            blocks = word_map(urel, rrel, sec, lo, hi)
            placed = place_content(objs, blocks, anchors, urel.tokens(sec))
        kinds = {}
        for n, addr, size in objs:
            raddr, rsize, how = placed[n]
            kinds[how.split()[0]] = kinds.get(how.split()[0], 0) + 1
            if raddr is None:
                print(f'UNPLACED {sec} {n} USA {addr:X}+{size:X} ({how})')
                continue
            if addr in anchors and anchors[addr] != raddr:
                print(f'MISMATCH {sec} {n}: region symbols.txt has {anchors[addr]:X}, mapping gives {raddr:X}')
                bad = True
            if how.startswith('resized'):
                print(f'NOTE {sec} {n} USA {addr:X}+{size:X} -> {raddr:X}+{rsize:X} ({how})')
            edits.append((sec, n, raddr, rsize))
        print(f'{a.version} {sec} {lo:X}-{hi:X}: {len(objs)} objects, {len(anchors)} anchored, {kinds}')
    # overlap check
    spans = sorted((s, r, r + z, n) for s, n, r, z in edits)
    for x, y in zip(spans, spans[1:]):
        if x[0] == y[0] and x[2] > y[1]:
            print(f'OVERLAP {x[3]} {x[1]:X}-{x[2]:X} / {y[3]} {y[1]:X}')
            bad = True
    if not a.apply or bad:
        if a.apply:
            print('not applied: fix the reports above')
        return 1 if bad else 0
    # rewrite: replace the region's line when the name exists, else insert next to its neighbour
    byname = {}
    for sec, n, r, z in edits:
        tail = re.sub(r'\s*size:0x[0-9A-Fa-f]+', '', uents[n][4])
        tail = tail.replace('type:object', f'type:object size:0x{z:X}', 1)
        byname[n] = (sec, f'{n} = {sec}:0x{r:08X};{tail}', r)
    out, done = list(rlines), set()
    for i, l in enumerate(out):
        m = LINE.match(l)
        if m and m[1] in byname:
            out[i] = byname[m[1]][1]
            done.add(m[1])
    for n in sorted(set(byname) - done, key=lambda n: byname[n][2]):
        sec, text, r = byname[n]
        pos, best = None, -1
        for i, l in enumerate(out):
            m = LINE.match(l)
            if m and m[2] == sec and best < int(m[3], 16) < r:
                pos, best = i + 1, int(m[3], 16)
        if pos is None:
            pos = next(i for i, l in enumerate(out) if (m := LINE.match(l)) and m[2] == sec)
        out.insert(pos, text)
    rpath.write_text('\n'.join(out))
    print(f'{a.version}: {len(done)} lines updated, {len(byname) - len(done)} inserted')
    return 0


if __name__ == '__main__':
    sys.exit(main())
