"""view_offsets.py FILE:TYPE...: the fields of several private structs of one record, by offset.

A type ending in * is a prefix (LiveCam*). Prints offset, size, and every name/type a view gives it; rows that
overlap without being equal are marked `!`.
"""
import collections
import re
import sys

SIZE = {'u8': 1, 's8': 1, 'char': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'int': 4, 'f32': 4, 'float': 4, 'BOOL': 4,
        'u64': 8, 's64': 8, 'f64': 8}
KNOWN = {'Vec3': (12, 4), 'S16Vec3': (6, 2), 'GXColor': (4, 1), 'Frustum': (0x84, 4)}


def structs(t):
    t = re.sub(r'/\*.*?\*/|//[^\n]*', '', t, flags=re.S)
    out = {}
    for m in re.finditer(r'(typedef )?struct\s*(\w+)?\s*\{([^{}]*)\}\s*(\w+)?\s*;', t):
        out[m[4] or m[2]] = m[3]
    for m in re.finditer(r'typedef (\w+) (\w+);', t):
        out.setdefault(m[2], m[1])
    return out


def size(ty, st):
    if ty in SIZE:
        return SIZE[ty], SIZE[ty]
    if ty in KNOWN:
        return KNOWN[ty]
    if ty in st:
        if '{' not in st[ty] and ';' not in st[ty]:
            return size(st[ty], st)
        f, n, a = fields(ty, st)
        return n, a
    raise KeyError(ty)


def num(s):
    return eval(s, {}) if re.fullmatch(r'[\s0-9a-fA-Fx+\-*]+', s) else 1


def fields(name, st):
    off, al, out = 0, 1, []
    for d in st[name].split(';'):
        d = ' '.join(d.split())
        if not d:
            continue
        m = re.match(r'(?:const |volatile |struct )*(\w+)\s*(.*)', d)
        for v in m[2].split(','):
            v = v.strip()
            ptr = '*' in v
            n, a = (4, 4) if ptr else size(m[1], st)
            c = 1
            for x in re.findall(r'\[([^\]]*)\]', v):
                c *= num(x)
            off = (off + a - 1) // a * a
            out.append((off, n * c, v, m[1]))
            off += n * c; al = max(al, a)
    return out, (off + al - 1) // al * al, al


if __name__ == '__main__':
    table = collections.defaultdict(collections.Counter)
    for arg in sys.argv[1:]:
        path, pat = arg.split(':')
        st = structs(open(path).read())
        for name in st:
            if name == pat or pat.endswith('*') and name.startswith(pat[:-1]):
                try:
                    f, n, _ = fields(name, st)
                except KeyError as e:
                    print('??', name, e); continue
                print(f'# {name} size {n:#x}')
                for o, s, v, ty in f:
                    if not re.match(r'\**(pad|unused|unk)', v):
                        table[o, s][ty + ' ' + v] += 1
    end = 0
    for (o, s), c in sorted(table.items()):
        print(f'{o:#05x} {s:#5x} {"!" if o < end else " "}', ', '.join(f'{k}({n})' for k, n in c.most_common()))
        end = max(end, o + s)
