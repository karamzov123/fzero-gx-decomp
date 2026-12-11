#!/usr/bin/env python3
"""Give a collapsed DOL unit native ownership of a data range.

  tu_own_data.py UNIT SECTION LO HI [--apply]

The unit's compiled SECTION must equal the retail bytes at LO..HI outside relocated words (trailing
alignment excepted).
Data-import units inside the range are deleted, a unit ending inside it or starting at LO is trimmed, a unit
holding the range in its middle is cut in two (the tail takes the name of its first symbol), the range
joins the unit's split and pool bindings into it are dropped. A tail that starts after padding the TU does
not emit (its first object is more aligned than the split says) needs that alignment in its definition and
split. Run gate.sh afterwards: the link hash in every region is the proof.
"""
import json, pathlib, re, struct, sys, tempfile
sys.path.insert(0, str(pathlib.Path(__file__).parent)); sys.path.insert(0, 'tools')
import devprobe as d, objsig

UNITS, SPLITS, IMPORTS = 'config/GFZE01/units.json', 'config/GFZE01/splits.txt', 'state/dataimports/GFZE01.json'
ORDER = ['.init', '.text', '.ctors', '.dtors', '.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2']


def retail(lo, n):
    b = open('orig/GFZE01/sys/main.dol', 'rb').read()
    off, addr, size = (struct.unpack('>18I', b[i:i + 72]) for i in (0, 72, 144))
    for o, a, s in zip(off, addr, size):
        if s and a <= lo < a + s:
            return b[o + lo - a:o + lo - a + n]
    raise SystemExit(f'0x{lo:08X} is not initialized DOL data')


def section_alignment(obj, name):
    shoff = struct.unpack_from('>I', obj, 32)[0]
    stride, count, names_index = struct.unpack_from('>HHH', obj, 46)
    headers = [struct.unpack_from('>IIIIIIIIII', obj, shoff + i * stride) for i in range(count)]
    names_header = headers[names_index]
    names = obj[names_header[4]:names_header[4] + names_header[5]]
    for header in headers:
        offset = header[0]
        if names[offset:names.index(b'\0', offset)].decode() == name:
            return max(1, header[8])
    raise SystemExit(f'compiled object has no {name} section')


def drop_definition(text, name):
    text, n = re.subn(rf'^extern [^;\n]*\b{name}\b[^;\n]*;\n', '', text, flags=re.M)
    pat = rf'#pragma explicit_zero_data on\n__declspec\(section "[^"]+"\)[^\n]*\b{name}\b.*?#pragma explicit_zero_data reset\n'
    text, m = re.subn(pat, '', text, count=1, flags=re.S)
    if m != 1:              # an uninitialized (.bss) import
        text, m = re.subn(rf'^__declspec\(section "[^"]+"\)[^\n=]*\b{name}\b[^\n=]*;\n', '', text, count=1, flags=re.M)
    if m != 1:
        raise SystemExit(f'cannot find the definition of {name}')
    return re.sub(r'\n{3,}', '\n\n', text)


def main():
    args = [x for x in sys.argv[1:] if x != '--apply']
    unit, sec, lo, hi = args[0], args[1], int(args[2], 16), int(args[3], 16)
    b = open('orig/GFZE01/sys/main.dol', 'rb').read()
    for a, s in zip(struct.unpack('>18I', b[72:144]), struct.unpack('>18I', b[144:216])):
        if s and a <= lo < a + s and hi > a + s:
            hi = a + s          # a split never runs past its section (the regions check this)
    units = json.load(open(UNITS)); imports = json.load(open(IMPORTS)); text = open(SPLITS).read()
    target = next(u for u in units if u['source'] == unit)
    nu = d.ninja_units(); mv, cf = nu['src/' + unit]
    plain = {k: v for k, v in target.items() if k != 'pool'}
    with tempfile.TemporaryDirectory() as td:
        obj = d.compile_all(pathlib.Path('src', unit).read_text(), mv, cf, td, plain)[0]
        p = pathlib.Path(td, 'u.o'); p.write_bytes(obj); sg = objsig.sig(p); got = sg['sections'].get(sec, b'')
        relocated = {o & ~3 for o, _, _, _ in sg['relocs'].get(sec, [])}
        compiled_align = section_alignment(obj, sec)
    if lo % compiled_align:
        raise SystemExit(f'{sec}: 0x{lo:X} violates compiled alignment {compiled_align}')
    if sec in ('.bss', '.sbss', '.sbss2'):
        if not got or got > hi - lo:
            raise SystemExit(f'{sec}: compiled size {got} does not fit 0x{lo:X}..0x{hi:X}')
    else:
        want = retail(lo, hi - lo)
        differs = isinstance(got, bytes) and any(i not in relocated and got[i:i + 4] != want[i:min(i + 4, len(got))] for i in range(0, len(got), 4))
        if not isinstance(got, bytes) or not got or len(got) > hi - lo or differs or any(want[len(got):]):
            raise SystemExit(f'{sec}: compiled {len(got) if isinstance(got, bytes) else got} bytes differ from retail 0x{lo:X}..0x{hi:X}')
    records = list(re.finditer(rf'^(\S+) = {re.escape(sec)}:0x([0-9A-F]+);([^\n]*)', open('config/GFZE01/symbols.txt').read(), re.M))
    syms = {m[1]: int(m[2], 16) for m in records}
    sizes = {m[1]: int(z[1], 16) for m in records if (z := re.search(r'\bsize:0x([0-9A-F]+)', m[3]))}
    for name, section, offset, size, bind in sg['defs']:
        # A local symbol (STB_LOCAL, e.g. MWCC's @N literals) cannot collide with another unit's name.
        if section == sec and bind != 0 and name in syms and (
                lo + offset != syms[name] or (sizes.get(name, 0) and size != sizes[name])):
            raise SystemExit(f'{name}: compiled extent {lo + offset:#x}+{size:#x} '
                             f'differs from retail {syms[name]:#x}+{sizes.get(name, 0):#x}')
    inside = {n for n, a in syms.items() if lo <= a < hi}
    end = lo + (got if isinstance(got, int) else len(got))
    beyond = sorted(n for n in inside if syms[n] >= end)
    if beyond:
        raise SystemExit(f'{sec}: the unit does not define {", ".join(beyond)}')
    delete, trim = [], []
    for u in units:
        if not u.get('data'):
            continue
        b = re.search(rf'^{re.escape(u["source"])}:\n((?:\t.*\n)*)', text, re.M)
        r = b and re.search(rf'\t{re.escape(sec)}\s+start:0x(\w+) end:0x(\w+)', b[1])
        if not r or int(r[2], 16) <= lo or int(r[1], 16) >= hi:
            continue
        (delete if lo <= int(r[1], 16) and int(r[2], 16) <= hi else trim).append((u, int(r[1], 16), int(r[2], 16)))
    print('delete', [u['source'] for u, _, _ in delete], 'trim', [u['source'] for u, _, _ in trim])
    # A trimmed unit's symbols are located through symbols.txt: one renamed there first would stay in the unit
    # (and a tail keeping its old name would delete its own source), so rename after applying.
    for u, _, _ in trim:
        unknown = [n for n in u['symbols'] if n not in syms]
        if unknown:
            raise SystemExit(f'{u["source"]}: {", ".join(unknown)} not in symbols.txt; rename after applying')
    if '--apply' not in sys.argv:
        return
    target_block = re.search(rf'^{re.escape(unit)}:\n((?:\t.*\n)*)', text, re.M)
    if not target_block:
        raise SystemExit(f'{unit}: missing split')
    lines = target_block[1].splitlines(True)
    existing = [line for line in lines if line.split()[0] == sec]
    if existing:
        if len(existing) != 1:
            raise SystemExit(f'{unit}: duplicate {sec} split')
        old = re.search(r'start:0x(\w+) end:0x(\w+) align:(\d+)', existing[0])
        if not old or not (lo <= int(old[1], 16) and int(old[2], 16) <= hi):
            raise SystemExit(f'{unit}: existing {sec} split is not contained in the requested range')
        lines.remove(existing[0])
        align = max(int(old[3]), compiled_align)
    else:
        align = compiled_align
    lines.append(f'\t{sec:<11} start:0x{lo:08X} end:0x{hi:08X} align:{align}\n')
    for u, a, b in trim:
        if a < lo and hi < b:           # the range is inside the unit: keep the head, the tail becomes its own unit
            src = pathlib.Path('src', u['source']); body = src.read_text()
            after = [n for n in u['symbols'] if n in syms and syms[n] >= hi]
            if not after:
                raise SystemExit(f'{u["source"]}: no symbol starts the tail at 0x{hi:X}')
            head, tail = body, body
            for n in u['symbols']:
                if n in inside or n in after:
                    head = drop_definition(head, n)
                if n not in after:
                    tail = drop_definition(tail, n)
            for n in [n for n in u['symbols'] if n in inside]:
                imports.pop(f'main:{n}', None)
            dest = f'dol/data/{after[0]}.c'
            src.write_text(head); pathlib.Path('src', dest).write_text(tail)
            u['symbols'] = [n for n in u['symbols'] if n not in inside and n not in after]
            unit_block = re.search(rf'^{re.escape(u["source"])}:\n((?:\t.*\n)*)', text, re.M)
            align = int(re.search(rf'\t{re.escape(sec)}\s+start:0x\w+ end:0x\w+ align:(\d+)', unit_block[1])[1])
            text = re.sub(rf'(^{re.escape(u["source"])}:\n(?:\t.*\n)*?\t{re.escape(sec)}\s+start:0x\w+ end:0x)\w+', rf'\g<1>{lo:08X}', text, flags=re.M)
            text = text[:unit_block.end()] + f'\n{dest}:\n\t{sec:<11} start:0x{hi:08X} end:0x{b:08X} align:{min(align, hi & -hi)}\n' + text[unit_block.end():]
            units.insert(units.index(u) + 1, {**u, 'source': dest, 'symbols': after})
            for n in u['symbols']:
                if f'main:{n}' in imports:
                    imports[f'main:{n}'].update(unit_size=lo - a, section_size=lo - a)
            for n in after:
                if f'main:{n}' in imports:
                    imports[f'main:{n}'].update(source=dest, unit_start=hi, unit_size=b - hi, section_size=b - hi)
            continue
        if lo <= a and hi < b:          # the unit keeps its tail, under the name of its new first symbol
            src = pathlib.Path('src', u['source']); body = src.read_text()
            for n in [n for n in u['symbols'] if n in inside]:
                body = drop_definition(body, n); u['symbols'].remove(n); imports.pop(f'main:{n}', None)
            dest = f'dol/data/{u["symbols"][0]}.c'
            pathlib.Path('src', dest).write_text(body); src.unlink()
            text = re.sub(rf'^{re.escape(u["source"])}:\n((?:\t.*\n)*?\t{re.escape(sec)}\s+start:0x)\w+', rf'{dest}:\n\g<1>{hi:08X}', text, flags=re.M)
            # the tail starts at hi now: its split alignment cannot exceed what hi satisfies
            text = re.sub(rf'^({re.escape(dest)}:\n(?:\t.*\n)*?\t{re.escape(sec)}\s+start:0x\w+ end:0x\w+ align:)(\d+)',
                          lambda m: m[1] + str(min(int(m[2]), hi & -hi)), text, flags=re.M)
            u['source'] = dest
            for n in u['symbols']:
                if f'main:{n}' in imports:
                    imports[f'main:{n}'].update(source=dest, unit_start=hi, unit_size=b - hi, section_size=b - hi)
            continue
        src = pathlib.Path('src', u['source']); body = src.read_text()
        for n in [n for n in u['symbols'] if n in inside]:
            body = drop_definition(body, n); u['symbols'].remove(n); imports.pop(f'main:{n}', None)
        src.write_text(body)
        text = re.sub(rf'(^{re.escape(u["source"])}:\n(?:\t.*\n)*?\t{re.escape(sec)}\s+start:0x\w+ end:0x)\w+', rf'\g<1>{lo:08X}', text, flags=re.M)
        for n in u['symbols']:
            if f'main:{n}' in imports:
                imports[f'main:{n}'].update(unit_size=lo - a, section_size=lo - a)
    for u, _, _ in delete:
        pathlib.Path('src', u['source']).unlink()
        for n in u['symbols']:
            imports.pop(f'main:{n}', None)
            h = pathlib.Path('include/dol/data', n + '.h')
            if h.exists():
                h.unlink()
        text = re.sub(rf'^{re.escape(u["source"])}:\n(?:\t.*\n)*\n?', '', text, flags=re.M)
    gone = {id(u) for u, _, _ in delete}
    units = [u for u in units if id(u) not in gone]
    m = re.search(rf'^{re.escape(unit)}:\n((?:\t.*\n)*)', text, re.M)
    lines.sort(key=lambda l: ORDER.index(l.split()[0]))
    text = text[:m.start(1)] + ''.join(lines) + text[m.end(1):]
    pool = {k: v for k, v in target.get('pool', {}).items() if v.split('+')[0] not in inside}
    if pool:
        target['pool'] = pool
    else:
        target.pop('pool', None)
    for region, m in list(target.get('pool_for', {}).items()):
        m = {k: v for k, v in m.items() if v.split('+')[0] not in inside}
        if m:
            target['pool_for'][region] = m
        else:
            del target['pool_for'][region]
    if not target.get('pool_for', True):
        del target['pool_for']
    open(SPLITS, 'w').write(text); raw = json.dumps(units, indent=2) + '\n'
    raw = re.sub(r'"matching_for": \[\n\s+([^\]]+?)\n\s+\]', lambda x: '"matching_for": [' + ', '.join(y.strip() for y in x[1].split(',')) + ']', raw)
    open(UNITS, 'w').write(raw)
    open(IMPORTS, 'w').write(json.dumps(imports, indent=2, sort_keys=True) + '\n')
    print('applied')


if __name__ == '__main__':
    main()
