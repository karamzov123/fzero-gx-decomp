"""Pair private padded structs of the C files with the owned header structs they are views of (R5).

  find_owned.py [FILE ...] [--min 0.5] [--all]

A private struct with pad members is a candidate view. For every struct a header under include/ defines, each named
member of the view must find a member of the same size at its offset; pairs are ranked by how many of them also carry the
same name. Prints FILE VIEW OWNED HEADER names/fields. --min is the least share of equal names, --all lists every pair and
not only the best. A pair is a lead: merge_views.py makes the edit and the three-region compile decides.
"""
import argparse, pathlib, re, subprocess, sys
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from clayout import Layout
from merge_views import flat, one_version

ROOT = pathlib.Path(__file__).resolve().parents[2]


def leaves(L, name):
    """(offset, size, member name) of every member, with nested structs and arrays taken apart"""
    out = []

    def go(n, at, depth):
        for o, sz, ty, fn, d, sub in flat(L, n):
            if fn.startswith('pad'): continue
            out.append((at + o, sz, fn))
            b = re.sub(r'\b(const|volatile|struct)\b', '', ty).strip(); k = 1
            for x in d: k *= x
            if d and k <= 64:
                for i in range(k): out.append((at + o + i * (sz // k), sz // k, fn))
            if '*' not in ty and b in L.structs and depth < 4 and k <= 64:
                for i in range(k): go(b, at + o + i * (sz // k), depth + 1)
            elif sz // max(k, 1) == 12:                      # a vector: its components
                for i in range(3): out.append((at + o + 4 * i, 4, fn + '_' + 'xyz'[i]))
    go(name, 0, 0)
    return out


def owned():
    heads = sorted((ROOT / 'include').rglob('*.h'))
    texts = {h: one_version(h.read_text(errors='replace'), 'GFZE01') for h in heads}
    L = Layout('\n'.join(texts.values())); res = {}
    for h, t in texts.items():
        for n in Layout(t).structs:
            if n in res or n not in L.structs: continue
            try: size = L.layout(n)[0]; f = leaves(L, n)
            except (KeyError, ValueError, SyntaxError, RecursionError, TypeError): continue
            at = {}
            for o, s, name in f: at.setdefault((o, s), set()).add(name)
            res[n] = (h, size, at)
    return res, '\n'.join(texts.values())


def views(t):
    """names of the padded structs a C file defines"""
    L = Layout(t)
    return [n for n, (k, b) in L.structs.items() if re.search(r'\bpad\w*\s*\[', b)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('files', nargs='*'); ap.add_argument('--min', type=float, default=0.5); ap.add_argument('--all', action='store_true')
    a = ap.parse_args(); own, head = owned()
    files = a.files or subprocess.run(['git', 'ls-files', 'src/rel/*.c', 'src/dol/*.c'], cwd=ROOT, capture_output=True, text=True).stdout.split()
    for f in files:
        t = one_version(pathlib.Path(f).read_text(errors='replace'), 'GFZE01'); L = Layout(t + '\n' + head)
        for v in views(t):
            try: size = L.layout(v)[0]; fs = [x for x in flat(L, v) if not x[3].startswith('pad')]
            except (KeyError, ValueError, SyntaxError, RecursionError, TypeError): continue
            if not fs: continue
            hits = []
            for n, (h, osize, at) in own.items():
                if n == v or osize < size: continue
                got = [at.get((x[0], x[1])) for x in fs]
                if not all(got): continue
                same = sum(x[3] in g for x, g in zip(fs, got))
                if same / len(fs) >= a.min: hits.append((same, -osize, n, h))
            for same, _, n, h in sorted(hits, reverse=True)[:None if a.all else 1]:
                print(f, v, n, h.relative_to(ROOT), f'{same}/{len(fs)}')


if __name__ == '__main__': main()
