"""Add members to an owned struct by splitting its padding (R5).

  add_fields.py HEADER STRUCT OFFSET:TYPE [OFFSET:TYPE ...]     (or --from FILE, one `+0xOFF TYPE` per line)

Each member is named unk_<OFFSET> (upper-case hex, CarBody style) and placed where a `u8 pad_X[N];` member covers
[OFFSET, OFFSET + size). The layout is recomputed with clayout.py afterwards and every new member must sit at its
offset with the struct size unchanged, else nothing is written. Offsets already covered by a member are skipped
and listed.
"""
import re, sys, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from clayout import Layout

SIZE = {'f32': 4, 's32': 4, 'u32': 4, 's16': 2, 'u16': 2, 'u8': 1, 's8': 1, 'f64': 8}


def struct_span(text, name):
    m = re.search(r'typedef\s+struct\s+' + name + r'\s*\{|typedef\s+struct\s*\{(?=[^{}]*\}\s*' + name + r'\s*;)', text)
    i = m.end(); depth = 1
    while depth: depth += {'{': 1, '}': -1}.get(text[i], 0); i += 1
    return m.end(), i - 1


def main(argv):
    hdr, name = argv[0], argv[1]
    items = []
    if '--from' in argv:
        for l in pathlib.Path(argv[argv.index('--from') + 1]).read_text().split('\n'):
            m = re.match(r'\s*\+?(0x[0-9A-Fa-f]+)\s+(\w+)', l)
            if m: items.append((int(m.group(1), 16), m.group(2)))
    for a in argv[2:]:
        if ':' in a:
            o, t = a.split(':'); items.append((int(o, 16), t))
    text = pathlib.Path(hdr).read_text()
    size0, _, fields0 = Layout(text).layout(name)
    skipped = []
    for off, ty in sorted(set(items)):
        sz = SIZE.get(ty) or (4 if ty.endswith('*') else None)
        if sz is None: skipped.append(f'+0x{off:X} {ty}: unknown size'); continue
        _, _, fields = Layout(text).layout(name)
        hit = [f for f in fields if f[0] <= off and off + sz <= f[0] + f[1]]
        if not hit or not hit[0][3].startswith('pad'):
            skipped.append(f'+0x{off:X} {ty}: covered by {hit[0][3] if hit else "nothing"}'); continue
        po, ps, pt, pn, pd, _ = hit[0]
        s, e = struct_span(text, name)
        body = text[s:e]
        m = re.search(r'^([ \t]*)u8\s+' + re.escape(pn) + r'\s*\[[^\]]*\]\s*;[^\n]*$', body, re.M)
        if not m: skipped.append(f'+0x{off:X}: pad {pn} not found'); continue
        ind = m.group(1); parts = []
        if off > po: parts.append(f'{ind}u8 pad_{po:X}[0x{off - po:X}];')
        parts.append(f'{ind}{ty} unk_{off:X};')
        if off + sz < po + ps: parts.append(f'{ind}u8 pad_{off + sz:X}[0x{po + ps - off - sz:X}];')
        body = body[:m.start()] + '\n'.join(parts) + body[m.end():]
        text = text[:s] + body + text[e:]
    size1, _, fields1 = Layout(text).layout(name)
    have = {(f[0], f[3]) for f in fields1}
    bad = [f'+0x{o:X}' for o, t in items if (o, f'unk_{o:X}') not in have and not any(s.startswith(f'+0x{o:X}') for s in skipped)]
    if size1 != size0 or bad:
        print(f'refused: size 0x{size0:X} -> 0x{size1:X}, misplaced {bad}'); return 1
    pathlib.Path(hdr).write_text(text)
    for s in skipped: print('  skipped ' + s)
    print(f'{name}: {len(items) - len(skipped)} members added, size 0x{size1:X}')


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
