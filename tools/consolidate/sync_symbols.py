#!/usr/bin/env python3
"""Make symbols.txt describe the data objects that one-unit TUs define (GFZE01).

  sync_symbols.py [--apply] [--rename-map OUT.json] UNIT_SOURCE:SECTION...

For each owned section, every global object of the compiled unit becomes a symbol with its real address and
size (dtk's guess may span several objects or their padding). An object still named
`OWNER__fzgx_offset_HEX` takes its address name in the TU and in symbols.txt. The last symbol ends with the section.
An object the TU names differently from symbols.txt is reported (NAME); `--rename-map OUT.json` collects those whose
symbols.txt name is a dtk address name ({old: new}), for `fzgx rename --map OUT.json` followed by
`tools/consolidate/rename_regions.py OUT.json` (sources, units, every region's symbols.txt, TU maps).
"""
import collections, json, pathlib, re, sys
sys.path.insert(0, str(pathlib.Path(__file__).parent)); sys.path.insert(0, 'tools')
import adopt_pool as A, objsig
import devprobe as d
import rel_define as R


def main():
    apply = '--apply' in sys.argv
    argv = sys.argv[1:]
    rename_out = argv[argv.index('--rename-map') + 1] if '--rename-map' in argv else None
    renames = {}
    units = json.load(open(A.UNITS)); nu = d.ninja_units()
    edits = {}
    for arg in [a for a in argv if not a.startswith('--') and a != rename_out]:
        src, sec = arg.split(':'); u = next(x for x in units if x['source'] == src and not x.get('data')); mod = u['module']
        tu = u.get('tu') or src
        lo, hi = A.ranges(open(A.splits_path(mod)).read())[src][sec]
        k = next(k for k in (f'src/{src}', f'build/GFZE01/gen/{src}') if k in nu)
        path = pathlib.Path('src', tu); text = path.read_text()
        sg = R.compile_text(text, *nu[k])
        n = A.size(sg['sections'][sec])
        path_s = A.symbols_path(mod); lines = edits.setdefault(path_s, open(path_s).read().split('\n'))
        at = {}
        for i, l in enumerate(lines):
            m = re.match(rf'(\S+) = {re.escape(sec)}:0x(\w+);', l)
            if m and lo <= int(m[2], 16) < hi:
                at[int(m[2], 16)] = i
        modid = re.search(r'lbl_(\d+)_', ' '.join(l for l in lines[:400] if 'lbl_' in l) or 'lbl_0_')
        defs = sorted((lo + v, z, nm) for nm, s, v, z, b in sg['defs'] if s == sec and b == 1 and z)
        out = []
        for a, z, nm in defs:
            name = nm
            m = re.fullmatch(r'(\w+)__fzgx_offset_\w+', nm)
            if m:
                name = re.match(r'(\S+) =', lines[at[a]])[1] if a in at else (f'lbl_{a:08X}' if mod == 'main' else re.sub(r'_[0-9A-F]+$', f'_{a:X}', m[1]) if re.fullmatch(r'lbl_\d+_\w+_[0-9A-F]+', m[1]) else None)
                if not name:
                    print('SKIP', nm); continue
                text = re.sub(rf'\b{nm}\b', name, text)
            if a in at:
                l = lines[at[a]]; have = re.match(r'(\S+) =', l)[1]
                if have != name:
                    print('NAME', hex(a), have, name)
                    if re.fullmatch(r'lbl_\w+_[0-9A-F]+', have) and not re.fullmatch(r'lbl_\w+_[0-9A-F]+', name):
                        renames[have] = name
                    continue
                new = re.sub(r'size:0x\w+', f'size:0x{z:X}', l) if 'size:' in l else l.replace('type:object', f'type:object size:0x{z:X}')
                if new != l: out.append((name, 'size', z)); lines[at[a]] = new
            else:
                prev = max((b for b in at if b < a), default=None)
                pos = at[prev] + 1 if prev is not None else next(i for i, l in enumerate(lines) if re.match(rf'\S+ = {re.escape(sec)}:0x(\w+);', l) and int(re.match(rf'\S+ = {re.escape(sec)}:0x(\w+);', l)[1], 16) > a)
                attr = ' force_active' if mod == 'main' else ' scope:global'
                lines.insert(pos, f'{name} = {sec}:0x{a:08X}; // type:object size:0x{z:X}{attr}')
                at = {b: (i + 1 if i >= pos else i) for b, i in at.items()}; at[a] = pos; out.append((name, 'new', z))
        for a, i in at.items():       # nothing may run past the next symbol or the section's end
            m = re.search(r'size:0x(\w+)', lines[i]); z = int(m[1], 16) if m else 0
            end = min([b for b in at if b > a] + [lo + n])
            if z and a + z > end and end > a:
                lines[i] = lines[i].replace(m[0], f'size:0x{end - a:X}'); out.append((lines[i].split(' ')[0], 'trim', end - a))
        print(arg, f'{lo:#x}+{n:#x}', out[:8], len(out))
        s2 = R.compile_text(text, *nu[k])
        assert s2 and s2['sections'] == sg['sections'], 'rename changed the object'
        if apply and text != path.read_text():
            path.write_text(text)
            for x in units:
                if x is u and x.get('pool'):
                    pass
    if rename_out:
        pathlib.Path(rename_out).write_text(json.dumps(renames, indent=1) + '\n')
        print('rename map:', renames)
    if apply:
        for p, lines in edits.items():
            pathlib.Path(p).write_text('\n'.join(lines))


if __name__ == '__main__':
    main()
