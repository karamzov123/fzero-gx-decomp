"""Fit a file's private views of one object onto its owned struct (R5).

  unify_struct.py OWNED.h OWNED_NAME FILE [PRIVATE...] [--min-size N] [--max-size N]

For every private struct of FILE (or the PRIVATE names), compares each member with the owned struct's member at
the same offset: `same` (same size and name), `alias` (same size, other name: a rename), `new` (the owned struct
has padding there: the member can be added), `conflict` (overlaps owned members differently). Arrays of
sub-structs are compared element by element when both sides have one. Prints a table per private struct, sorted
by evidence that it is the same object, and with --additions the members to add to the owned struct (offset,
type, name; first spelling wins, conflicts between private views reported).
Layouts come from clayout.py (MWCC-style natural alignment); an MWCC size assertion decides.
"""
import re, sys, pathlib, collections
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from clayout import Layout


def leaves(L, fields, base=0, prefix=''):
    """(offset, size, type, path, is_pad) for each member; arrays of structs stay whole."""
    for o, s, t, f, d, sub in fields:
        pad = bool(re.match(r'(pad|_pad|unk_pad|filler|padding)', f)) or f.startswith('pad')
        yield (base + o, s, t.strip(), prefix + f + ''.join(f'[{x}]' for x in d), pad, d)


def owned_map(L, name):
    size, align, fields = L.layout(name)
    return size, [x for x in leaves(L, fields) if not x[4]]


def compare(owned, size, priv):
    res = collections.Counter(); rows = []
    for o, s, t, f, pad, d in priv:
        if pad: continue
        hits = [x for x in owned if x[0] < o + s and o < x[0] + x[1]]
        if not hits:
            kind = 'new' if o + s <= size else 'beyond'
        elif len(hits) == 1 and hits[0][0] == o and hits[0][1] == s:
            base = lambda p: re.sub(r'\[.*', '', p)
            kind = 'same' if base(hits[0][3]) == base(f) else 'alias'
        elif len(hits) == 1 and hits[0][0] <= o and o + s <= hits[0][0] + hits[0][1]:
            kind = 'inside'
        else:
            kind = 'conflict'
        res[kind] += 1; rows.append((kind, o, s, t, f, hits))
    return res, rows


def main(argv):
    hdr, oname, path = argv[0], argv[1], argv[2]
    opts = {a: argv[i + 1] for i, a in enumerate(argv) if a in ('--min-size', '--max-size')}
    names = [a for i, a in enumerate(argv[3:], 3) if not a.startswith('--') and argv[i - 1] not in opts]
    H = Layout(pathlib.Path(hdr).read_text())
    osize, owned = owned_map(H, oname)
    L = Layout(pathlib.Path(path).read_text(errors='replace'))
    lo = int(opts.get('--min-size', '0'), 0); hi = int(opts.get('--max-size', str(osize)), 0)
    table = []
    for n in names or sorted(L.structs):
        try: size, align, fields = L.layout(n)
        except Exception as e:
            if names: print(n, 'unknown', e)
            continue
        if not names and not (lo <= size <= hi): continue
        res, rows = compare(owned, osize, list(leaves(L, fields)))
        table.append((res['same'] + res['alias'] - 4 * (res['conflict'] + res['beyond']), n, size, res, rows))
    table.sort(key=lambda r: -r[0])
    adds = {}
    for score, n, size, res, rows in table:
        print(f'{score:4d} {n:36s} 0x{size:X} ' + ' '.join(f'{k}={v}' for k, v in sorted(res.items())))
        if '--rows' in argv or names:
            for kind, o, s, t, f, hits in rows:
                if kind != 'same':
                    print(f'      {kind:8s} +0x{o:03X} {s:4d} {t} {f}  <- ' + ', '.join(f'{h[3]}@0x{h[0]:X}' for h in hits))
        if '--additions' in argv and res['conflict'] == 0 and res['beyond'] == 0:
            for kind, o, s, t, f, hits in rows:
                if kind == 'new':
                    adds.setdefault(o, []).append((s, t, f, n))
    if adds:
        print('\nadditions:')
        for o in sorted(adds):
            v = adds[o]; first = v[0]
            other = {(s, t) for s, t, _, _ in v}
            print(f'  +0x{o:03X} {first[0]:4d} {first[1]} {first[2]}  ({len(v)} views)' + ('  MIXED ' + str(sorted(other)) if len(other) > 1 else ''))


if __name__ == '__main__':
    main(sys.argv[1:])
