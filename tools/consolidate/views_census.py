"""Census of byte-offset views (R5): `*(T *)(BASE + 0xNN)` / `*(T *)((u8 *)BASE + 0xNN)` dereferences, grouped by
file, enclosing function and base expression, so one typed layout can retire a whole cluster.

  views_census.py [PATH...] [--top N] [--base NAME] [--fields] [--skip FILE]

Default PATH is src/rel. Prints the clusters with the most sites: file, base, sites, distinct offsets, the
access types seen. --base NAME restricts to bases containing NAME; --fields prints offset -> types for each
cluster (the draft of a struct); --skip FILE hides `path:func` entries listed in a markdown file (such as
state/r5_deferred.md). Same pattern family as `offset_views` in tools/scope_metrics.py.
"""
import re, sys, pathlib, collections, bisect
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from name_bundle import functions

VIEW = re.compile(
    r'\*\s*\(\s*((?:const\s+|volatile\s+)*[A-Za-z_]\w*\s*\*+)\s*\)\s*'                 # *(T *)
    r'\(\s*(?:\(\s*(?:const\s+)?(?:u8|s8|char|unsigned char)\s*\*\s*\)\s*)?'            # ( [(u8 *)]
    r'(\(?[A-Za-z_][\w.\->\[\]()]*?\)?)\s*([+-])\s*(0x[0-9A-Fa-f]+|\d+)\s*\)')          # BASE + OFF )
DEFINE = re.compile(r'^\s*#\s*define\s+([A-Za-z_]\w*)')
SKIP_ENTRY = re.compile(r'`([^`\s]+\.c:[^`\s]+)`')


def enclosing_macro(lines, line_idx):
    i = line_idx
    while i >= 0:
        m = DEFINE.match(lines[i])
        if m:
            return f'macro:{m.group(1)}'
        if i > 0 and lines[i - 1].rstrip().endswith('\\'):
            i -= 1
            continue
        break
    return '(file scope)'


def load_skip(path):
    text = pathlib.Path(path).read_text(errors='replace')
    return set(SKIP_ENTRY.findall(text))


def scan(paths):
    out = collections.defaultdict(list)
    for root in paths:
        files = [pathlib.Path(root)] if root.endswith('.c') else pathlib.Path(root).rglob('*.c')
        for p in files:
            t = p.read_text(errors='replace')
            lines = t.splitlines()
            fns = functions(t); starts = [s for _, s, _ in fns]
            for m in VIEW.finditer(t):
                k = bisect.bisect_right(starts, m.start()) - 1
                line = t.count('\n', 0, m.start()) + 1
                if k >= 0 and fns[k][2] > m.start():
                    fn = fns[k][0]
                else:
                    fn = enclosing_macro(lines, line - 1)

                ty, base, sign, off = m.groups()
                off = int(off, 0) * (-1 if sign == '-' else 1)
                out[(str(p), fn, base.strip('() '))].append((off, re.sub(r'\s+', ' ', ty), line))
    return out


def main(argv):
    top = int(argv[argv.index('--top') + 1]) if '--top' in argv else 40
    base = argv[argv.index('--base') + 1] if '--base' in argv else None
    skip_file = argv[argv.index('--skip') + 1] if '--skip' in argv else None
    skip_idx = {i for a in ('--top', '--base', '--skip') if a in argv for i in (argv.index(a), argv.index(a) + 1)}
    paths = [a for i, a in enumerate(argv) if i not in skip_idx and not a.startswith('--')] or ['src/rel']
    c = scan(paths)
    deferred = load_skip(skip_file) if skip_file else set()
    rows = sorted(c.items(), key=lambda kv: -len(kv[1]))
    if base: rows = [r for r in rows if base in r[0][2]]
    if deferred:
        rows = [r for r in rows if f'{r[0][0]}:{r[0][1]}' not in deferred]
    total = sum(len(v) for v in c.values())
    shown_total = sum(len(v) for _, v in rows)
    extra = f' ({shown_total} active after --skip)' if deferred else ''
    print(f'{total} views in {len(c)} (file, function, base) clusters{extra}')
    for (f, fn, b), v in rows[:top]:
        offs = sorted({o for o, _, _ in v})
        types = collections.Counter(t for _, t, _ in v)
        print(f'{len(v):4d}  {f}:{fn}  base={b}  offsets={len(offs)}  types={dict(types.most_common(4))}')
        if '--fields' in argv:
            by = collections.defaultdict(collections.Counter)
            for o, t, ln in v: by[o][t] += 1
            for o in sorted(by):
                print(f'        +0x{o:X}: {dict(by[o])}')


if __name__ == '__main__':
    main(sys.argv[1:])
