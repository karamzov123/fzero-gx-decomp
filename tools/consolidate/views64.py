#!/usr/bin/env python3
"""views64.py [--all] [NAME...]: partial struct views that read the wrong field where a pointer has 8 bytes.

Two files may describe one object with different structs. With 4-byte pointers the offsets agree; with 8-byte pointers
a view with padding in place of pointers does not. For every shared function or variable, and for every cast from one
struct pointer to another, the fields of the two layouts are paired by their 32-bit offset and must share the 64-bit one.
The struct of the defining file is the reference (else the one with most fields). Fields that the reference pads out
are not judged. A cast of `header + 1` names what follows the header in memory, not the header itself: such casts are only
counted, because sizeof() places the data on either machine (data that comes from a file has to be laid out anew once,
when it is loaded). Needs clang and the generated headers of a GFZE01 build. NAME limits the output to symbols or structs.
"""
import collections, concurrent.futures as cf, functools, re, subprocess, sys

BASE = '-std=c11 -ffreestanding -fsyntax-only -w -ferror-limit=0 -Iinclude -Ibuild/GFZE01/include -Ibuild/hostc -DVERSION=0 -DBUILD_VERSION=0'.split()
SIZES = {'u8': 1, 's8': 1, 'char': 1, 'signed char': 1, 'unsigned char': 1, 'BOOL8': 1, 'u16': 2, 's16': 2, 'short': 2, 'unsigned short': 2,
         'u64': 8, 's64': 8, 'f64': 8, 'double': 8, 'OSTime': 8, 'long long': 8, 'unsigned long long': 8}
BEHIND = re.compile(r'\([\w ]+\*\)\s*\([\w.>-]+ \+ 1\)')     # (Element *)(header + 1), at the cast
PAD = re.compile(r'(?:^|_)(?:pad|unk|unused|unread|gap|filler)', re.I)
QUAL = re.compile(r'\b(?:const|volatile|extern|static)\b ?')
# accessors that hand out a record as void * or u8 *
ACCESSORS = {'car_get_body': 'CarBody', 'car_get_progress': 'CarProgress', 'phys_get_obj': 'PhysObj', 'coli_get_state': 'ColiState',
             'free_camera_get': 'CameraState', 'game_camera_get': 'GameCamera'}


def clang(target, *more):
    p = subprocess.run(['clang', '--target=' + target, *BASE, *more], capture_output=True)
    return p.stdout.decode('utf-8', 'replace')


def layouts(path, target):
    """record name -> (size, [(offset, depth, type, member)])"""
    out = {}
    for block in clang(target, '-Xclang', '-fdump-record-layouts-complete', path).split('*** Dumping AST Record Layout')[1:]:
        rows = []; size = 0
        for line in block.split('\n'):
            m = re.match(r'\s*(\d+)(:[\d-]+)? \|( +)(.+)$', line)
            if m:
                depth = (len(m[3]) - 1) // 2; text = QUAL.sub('', m[4]).strip()
                if depth == 0: rows.append((int(m[1]), 0, text, '')); continue
                t, _, name = text.rpartition(' ')
                rows.append((int(m[1]), depth, t.strip(), name + (m[2] or '')))
            z = re.search(r'\[sizeof=(\d+)', line)
            if z: size = int(z[1])
        if rows: out[re.sub(r'^(?:struct|union) ', '', rows[0][2])] = (size, rows[1:])
    return out


def width(t, big):
    t = t.strip()
    if '*' in t or t in ('uintptr_t', 'intptr_t', 'size_t'): return 8 if big else 4
    return SIZES.get(t, 4)


def leaves(name, small, big, depth=0):
    """[(off32, off64, elem32, elem64, count, member)] of a record, nested records and their arrays expanded"""
    if name not in small or name not in big or depth > 6: return []
    a, b = small[name][1], big[name][1]; out = []
    if len(a) != len(b): return []
    for i, (x, y) in enumerate(zip(a, b)):
        if i + 1 < len(a) and a[i + 1][1] > x[1]: continue       # a record: its members follow
        m = re.match(r'(.*?)((?:\[\d+\])*)$', x[2]); t = re.sub(r'^(?:struct|union) ', '', m[1].strip()); n = 1
        for q in re.findall(r'\[(\d+)\]', m[2]): n *= int(q)
        if t in small and '*' not in t:
            inner = leaves(t, small, big, depth + 1); s, l = small[t][0], big.get(t, (0,))[0]
            for k in range(min(n, 64)):
                out += [(x[0] + k * s + o, y[0] + k * l + p, e, f, c, f'{x[3]}[{k}].{w}') for o, p, e, f, c, w in inner]
        else: out.append((x[0], y[0], width(t, 0), width(t, 1), n, x[3]))
    return out


def scan(path):
    small, big = layouts(path, 'powerpc-unknown-eabi'), layouts(path, 'x86_64-linux-gnu')
    decls = []; casts = set(); line = 0; stack = []
    strip = lambda t: re.sub(r'^(?:struct|union) ', '', QUAL.sub('', t).strip())
    def record(t):
        t = strip(t); m = re.match(r'(\w+) ?(?:\*|\[)', t)
        if t in small: return t
        return m[1] if m and m[1] in small and t.count('*') < 2 else None
    for s in clang('powerpc-unknown-eabi', '-Xclang', '-ast-dump', '-fno-color-diagnostics', path).split('\n'):
        m = re.match(r'([| `-]*)(\w+) 0x\w+ (.*)', s)
        if not m: continue
        d, kind, rest = len(m[1]), m[2], m[3]
        loc = re.search(r'<([^>]*)>', rest)
        begin = None
        for q in re.finditer(r'(?:(?:line|\.[ch]):(\d+)|col):(\d+)', loc[1] if loc else ''):
            line = int(q[1] or line); begin = begin or (line, int(q[2]))
        types = re.findall(r"'([^']*)'", rest)
        while stack and stack[-1][0] >= d: stack.pop()
        if d == 2 and kind in ('FunctionDecl', 'VarDecl') and types:
            nm = re.search(r"(\w+) '", rest)
            if nm and ' static' not in rest:
                parts = [types[0]]
                if kind == 'FunctionDecl':
                    f = re.match(r'(.*?) ?\((.*)\)$', types[0])
                    parts = [f[1]] + re.split(r', (?![^()]*\))', f[2]) if f else []
                decls.append([nm[1], [record(p) for p in parts], ' extern' not in rest if kind == 'VarDecl' else False])
                if kind == 'FunctionDecl': stack.append((d, 'fn', decls[-1]))
        elif kind == 'CompoundStmt' and stack and stack[-1][1] == 'fn': stack[-1][2][2] = True
        if stack and stack[-1][1] == 'cast' and types:
            to = stack[-1][2]; fr = record(types[0])
            call = kind == 'DeclRefExpr' and re.search(r"Function 0x\w+ '(\w+)'", rest)
            if call: fr = ACCESSORS.get(call[1])
            if kind in ('CallExpr', 'ParenExpr') and not fr: pass
            elif kind == 'ImplicitCastExpr' and 'LValueToRValue' not in rest and ('Decay' not in rest or 'FunctionToPointerDecay' in rest): pass
            else:
                at = stack.pop()[3]
                if fr and fr != to: casts.add((to, fr, *at))
        if (kind == 'CStyleCastExpr' or kind == 'ImplicitCastExpr' and '<BitCast>' in rest) and types and '*' in types[0] and record(types[0]): stack.append((d, 'cast', record(types[0]), begin or (line, 1)))
    names = {r for _, rs, _ in decls for r in rs if r} | {x for c in casts for x in c[:2]}
    return path, decls, casts, {n: tuple(leaves(n, small, big)) for n in names}


@functools.cache
def breaks(view, truth):
    if view == truth: return ()
    bad = []
    for o, p, _, _, _, member in view:
        if PAD.search(member.split('.')[-1]): continue
        hits = [(tp + (o - to) // e * f + (o - to) % e, tm) for to, tp, e, f, n, tm in truth if to <= o < to + e * n]
        if hits and not any(w == p or PAD.search(tm.split('.')[-1]) for w, tm in hits): bad.append((member, o, hits[0][1]))
    return tuple(bad)      # a union gives several hits: one that agrees is enough


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('-')]
    files = [f for f in subprocess.run(['git', 'ls-files', 'src'], capture_output=True, text=True).stdout.split() if f.endswith('.c')]
    with cf.ProcessPoolExecutor(8) as pool: res = list(pool.map(scan, files, chunksize=4))
    lay = {f: l for f, _, _, l in res}; anywhere = {n: v for l in lay.values() for n, v in l.items() if v}; by = collections.defaultdict(dict); defs = {}
    for f, decls, _, _ in res:
        for name, recs, isdef in decls:
            old = by[name].get(f)
            if not old or isdef: by[name][f] = recs
            if isdef: defs.setdefault(name, f)
    found = collections.defaultdict(lambda: (set(), [])); behind = collections.Counter()
    for name, per in by.items():
        for i in range(max(map(len, per.values()))):
            have = {f: r[i] for f, r in per.items() if i < len(r) and r[i] and lay[f].get(r[i])}
            if len(have) < 2: continue
            d = defs.get(name); ref = d if d in have else max(have, key=lambda f: len(lay[f][have[f]]))
            for f, r in have.items():
                bad = breaks(lay[f][r], lay[ref][have[ref]])
                if bad: found[(f, r, have[ref], ref)][0].add(name); found[(f, r, have[ref], ref)][1][:] = bad
    for f, _, casts, l in res:
        text = open(f, encoding='utf-8', errors='replace').read().split('\n')
        for to, fr, line, col in casts:
            if fr in ACCESSORS.values() and not l.get(fr): l = {**l, fr: anywhere.get(fr)}
            if not l.get(to) or not l.get(fr): continue
            a, b = (to, fr) if len(l[to]) <= len(l[fr]) else (fr, to)
            bad = breaks(l[a], l[b])
            if bad and line <= len(text) and BEHIND.match(text[line - 1].encode()[col - 1:].decode('utf-8', 'replace')): behind[f'{to} behind {fr}'] += 1; continue
            if bad: found[(f, a, b, f)][0].add(f'cast:{line}'); found[(f, a, b, f)][1][:] = bad
    rows = [(f, r, t, ref, sorted(s), bad) for (f, r, t, ref), (s, bad) in found.items()]
    if args: rows = [x for x in rows if set(args) & {x[1], x[2], *x[4]}]
    rows.sort(key=lambda x: (x[2], x[0]))
    for f, r, t, ref, syms, bad in rows:
        print(f'{f}: {r} is {t}{"" if ref == f else " of " + ref.split("/")[-1]}; {len(bad)} fields, first {bad[0][0]} at {bad[0][1]:#x}'
              f' ({bad[0][2]}); {", ".join(syms if "--all" in sys.argv else syms[:3])}{"" if len(syms) < 4 or "--all" in sys.argv else f" +{len(syms) - 3}"}')
    print(f'{len(rows)} views in {len({x[0] for x in rows})} files')
    print('not views, casts to the data behind a header: ' + (', '.join(f'{k} ({n})' for k, n in sorted(behind.items())) or 'none'))


if __name__ == '__main__': main()
