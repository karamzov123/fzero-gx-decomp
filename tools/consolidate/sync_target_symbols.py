#!/usr/bin/env python3
"""Make symbols.txt describe the data objects that each built unit defines (GFZE01).

  python3 tools/consolidate/sync_target_symbols.py [--apply] [--unit NAME ...] [--module MODULE ...]

objdiff credits a data section only when every target symbol pairs with a base symbol of the
same name and size. dtk's target symbols come from symbols.txt, which can still carry the
split-time guesses: one symbol spanning several objects, 4-byte labels inside 8-byte objects,
address names where the source defines a named static, or no symbol at all for a compiler
string or literal (`@142`). For every unit whose data section is below 100%, this rewrites the
section's symbols.txt range to the built object's symbols: sizes, names, local scope for local
objects, and removal of labels that the built object does not define. Retail sections end on
their alignment, so a built section up to 31 bytes shorter leaves that tail as a dtk gap.

GFZJ01 and GFZP01 place a unit's split ranges by the names they share with USA, but only for
units that match that version (`matching_for`); other versions link their own assembly there.
When an edit leaves such a range no shared name, the region's symbols.txt takes the same edit,
but only if it holds the same objects (names and addresses) moved by one delta; otherwise the
section is skipped in every version. Regional fragments resolve names through their own
version's symbols.txt, so they do not hold a USA name in place.

The built object is the truth only because the link already matches retail (`ninja` must end
with all 16 hashes OK before and after). A section is left alone, and reported, when its built
size exceeds retail (the TU still emits bytes the link strips) or when a name to drop is
referenced by any source file other than the unit's own. An extern inline function's weak static
constants (msl/math.h's sqrtf) do not count: the link keeps one copy, so they are left out.
"""
import argparse, collections, json, pathlib, re, subprocess, sys

VERSION = 'GFZE01'
B = pathlib.Path('build', VERSION)


def objdump():
    return next(pathlib.Path('build/binutils').glob('*objdump'))


def symtab(path):
    """{section: {offset: [(size, name, local)]}} and section sizes of one object."""
    od = str(objdump())
    out = subprocess.run([od, '-t', '-h', str(path)], capture_output=True, text=True).stdout
    secs, sizes = collections.defaultdict(lambda: collections.defaultdict(list)), {}
    for l in out.splitlines():
        m = re.match(r'\s*\d+\s+(\S+)\s+([0-9a-f]{8})\s', l)
        if m:
            sizes[m[1]] = int(m[2], 16)
            continue
        m = re.match(r'([0-9a-f]{8}) (.)(.{6}) (\S+)\s+([0-9a-f]{8}) (.*)$', l)
        if not m:
            continue
        off, bind, flags, sec, size, name = m.groups()
        if sec in ('*ABS*', '*UND*', '*COM*') or sec.startswith('.text') or flags[-1] in 'dfF':
            continue
        if name.startswith('.hidden '):
            continue
        secs[sec][int(off, 16)].append((int(size, 16), name, bind == 'l'))
    return secs, sizes


def drop_weak_statics(secs, sizes):
    """Remove an extern inline function's static constants (`_half$localstatic3$sqrtf`) from a
    built object. MWCC emits them as weak objects at the start of the section in every file that
    includes the header (msl/math.h), and the link keeps at most one copy, so the retail target
    section never holds them. objdiff pairs the target's symbols and ignores the extra ones; the
    rest of the section is described at its offset after them."""
    for sec, offs in secs.items():
        weak = sorted((o, e) for o, es in offs.items() for e in es if '$localstatic' in e[1])
        if not weak:
            continue
        w = 0
        for o, (z, _, _) in weak:
            if o != w:
                break
            w += z
        else:
            secs[sec] = collections.defaultdict(list, {o - w: [e for e in es if '$localstatic' not in e[1]]
                                                       for o, es in offs.items() if o >= w})
            sizes[sec] -= w


def symbols_path(module):
    return pathlib.Path('config', VERSION, 'symbols.txt' if module == 'main' else f'{module}/symbols.txt')


LINE = re.compile(r'^(\S+) = (\.\w+):0x([0-9A-Fa-f]+);(.*)$')


def address_name(module, sec, addr, lines):
    """dtk's address name for an object: lbl_8XXXXXXX in the DOL, lbl_<n>_<section>_<HEX> in a REL."""
    if module == 'main':
        return f'lbl_{addr:08X}'
    n = next(m[1] for l in lines if (m := re.match(r'lbl_(\d+)_\w+_[0-9A-F]+ =', l)))
    return f'lbl_{n}_{sec.lstrip(".")}_{addr:X}'


_REGION_ONLY = None


def region_only_sources():
    """Source files built only for other versions (regional fragments): they resolve names through
    their own version's symbols.txt, which a USA edit leaves alone unless it is mirrored."""
    global _REGION_ONLY
    if _REGION_ONLY is None:
        p = pathlib.Path('config', VERSION, 'regional_fragments.json')
        frags = json.loads(p.read_text()) if p.exists() else []
        _REGION_ONLY = {f'src/{f.get("tu") or f["source"]}' for f in frags
                        if VERSION not in (f.get('matching_for') or [])}
    return _REGION_ONLY


def matching_versions(src, name=None):
    """Versions that build the unit at `src` (src/...): only these place its split ranges.
    `name` is the objdiff unit name; a TU with several units answers for the one that owns the section."""
    units = json.load(open(pathlib.Path('config', VERSION, 'units.json')))
    if name and '/' in name:
        own = 'src/' + name.split('/', 1)[1] + '.c'
        for u in units:
            if f'src/{u["source"]}' == own:
                return set(u.get('matching_for') or (VERSION, *REGIONS)) if u.get('status') == 'matching' else set()
    for u in units:
        if f'src/{u["source"]}' == src or f'src/{u.get("tu")}' == src:
            if u.get('status') != 'matching':
                return set()
            return set(u.get('matching_for') or (VERSION, *REGIONS))
    return {VERSION, *REGIONS}


def referenced(name, own):
    """Source files other than the unit's own that use `name` (a bare `extern` declaration or a
    comment is not a use)."""
    out = subprocess.run(['git', 'grep', '-n', '-w', '-F', name, '--', 'src', 'include', 'asm'],
                         capture_output=True, text=True).stdout.splitlines()
    decl = re.compile(rf'^\s*extern\b[^;()]*\b{re.escape(name)}\b[^;()]*;\s*$')
    users = set()
    for l in out:
        path, _, text = l.split(':', 2)
        if (path not in own and path not in region_only_sources() and not decl.match(text)
                and not text.lstrip().startswith(('//', '/*', '*'))):
            users.add(path)
    return sorted(users)


REGIONS = ('GFZJ01', 'GFZP01')


def entries(lines, sec):
    """{name: (address, size, line index)} of one section in a symbols.txt."""
    out = {}
    for i, l in enumerate(lines):
        m = LINE.match(l)
        if m and m[2] == sec:
            z = re.search(r'size:0x(\w+)', m[4])
            out.setdefault(m[1], (int(m[3], 16), int(z[1], 16) if z else 0, i))
    return out


def mirror(rlines, sec, old, new):
    """Edit a region's symbols.txt like USA's, or say why that is not safe.

    configure.py places a region's copy of a split range by the USA names it shares with the
    region, which must all move by one delta. If the USA edit keeps such a name, the region
    needs nothing. Otherwise the region must hold only old USA lines, moved by one delta (its
    symbols.txt may omit some), and takes the new lines moved by the same delta."""
    ent = entries(rlines, sec)
    parse = lambda ls: [(LINE.match(l)[1], int(LINE.match(l)[3], 16), l) for l in ls]
    o, n = parse(old), parse(new)
    deltas = {ent[nm][0] - a for nm, a, _ in o if nm in ent}
    if len(deltas) != 1:
        return None, 'region names do not move together'
    d = deltas.pop()
    kept = [nm for nm, a, _ in n if nm in ent]
    if kept and all(ent[nm][0] - a == d for nm, a, _ in n if nm in ent):
        return rlines, None
    lo, hi = min(a for _, a, _ in o), max(a for _, a, _ in o)
    have = sorted((v[2], nm, v[0]) for nm, v in ent.items() if lo + d <= v[0] <= hi + d)
    if not set((nm, a) for _, nm, a in have) <= set((nm, a + d) for nm, a, _ in o):
        return None, 'region objects differ from USA'
    shifted = lambda l, a: re.sub(r':0x[0-9A-Fa-f]+;', f':0x{a + d:08X};', l, count=1)
    idx = sorted(h[0] for h in have)
    drop = set(idx[1:])
    out = [l for i, l in enumerate(rlines) if i not in drop]
    out[idx[0]:idx[0] + 1] = [shifted(l, a) for _, a, l in n]
    return out, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--unit', action='append', default=[])
    ap.add_argument('--module', action='append', default=[])
    a = ap.parse_args()
    report = json.load(open(B / 'report.json'))
    cfg = {u['name']: u for u in json.load(open('objdiff.json'))['units']}
    files, sources = {}, {}
    done, skipped = [], []
    for u in report['units']:
        name = u['name']; mod = name.split('/')[0]
        if a.unit and name not in a.unit or a.module and mod not in a.module:
            continue
        c = cfg.get(name)
        if not c or 'base_path' not in c:
            continue
        bad = [s['name'] for s in u.get('sections', [])
               if not s['name'].startswith('.text') and (s.get('fuzzy_match_percent') or 0) < 100]
        if not bad:
            continue
        T, tsz = symtab(c['target_path']); Bs, bsz = symtab(c['base_path'])
        drop_weak_statics(Bs, bsz)
        src = (c.get('metadata') or {}).get('source_path') or ''
        own = {src} if src else set()
        sp = symbols_path(mod)
        lines = files.setdefault(sp, sp.read_text().split('\n'))
        for sec in bad:
            if not (tsz.get(sec) is not None and bsz.get(sec) is not None and 0 <= tsz[sec] - bsz[sec] < 32):
                skipped.append((name, sec, f'size target {tsz.get(sec)} built {bsz.get(sec)}')); continue
            # section base address from a target symbol that symbols.txt places
            idx = {}
            for i, l in enumerate(lines):
                m = LINE.match(l)
                if m and m[2] == sec:
                    idx.setdefault(m[1], []).append((i, int(m[3], 16)))
            base = None
            for off, entries in T[sec].items():
                for _, nm, _ in entries:
                    if nm in idx and len(idx[nm]) == 1:
                        base = idx[nm][0][1] - off; break
                if base is not None:
                    break
            if base is None:
                skipped.append((name, sec, 'no anchor symbol')); continue
            lo, hi = base, base + tsz[sec]
            have = {}   # address -> line index
            for i, l in enumerate(lines):
                m = LINE.match(l)
                if m and m[2] == sec and lo <= int(m[3], 16) < hi:
                    have.setdefault(int(m[3], 16), []).append(i)
            want = {}
            for off, entries in Bs[sec].items():
                ents = [e for e in entries if e[0] > 0]
                if len(ents) > 1:
                    want = None; break
                if ents:
                    want[base + off] = ents[0]
            if want is None:
                skipped.append((name, sec, 'two built objects at one offset')); continue
            plan, block = [], None
            for addr, idxs in have.items():
                for i in idxs:
                    old = LINE.match(lines[i])[1]
                    if addr not in want or want[addr][1] != old:
                        refs = referenced(old, own)
                        if refs:
                            block = f'{old} is named by {refs[:3]}'
            if block:
                skipped.append((name, sec, block)); continue
            new_lines, renames = [], {}
            for addr in sorted(want):
                z, nm, local = want[addr]
                if '__fzgx_offset_' in nm:   # interior-reference scaffolding: the object takes its address name
                    to = address_name(mod, sec, addr, lines)
                    if any(LINE.match(l) and LINE.match(l)[1] == to for l in lines) and addr not in have \
                            or referenced(nm, own) or referenced(to, own):
                        block = f'cannot rename {nm} to {to}'; break
                    renames[nm] = to; nm = to
                scope = 'scope:local' if local else 'scope:global'
                if addr in have:
                    tail = LINE.match(lines[have[addr][0]])[4]
                    tail = re.sub(r'size:0x\w+', f'size:0x{z:X}', tail) if 'size:' in tail \
                        else tail.replace('type:object', f'type:object size:0x{z:X}')
                    if 'scope:' in tail:
                        if local or 'scope:local' in tail:
                            tail = re.sub(r'scope:\w+', scope, tail)
                    elif local:
                        tail = tail.replace(f'size:0x{z:X}', f'size:0x{z:X} {scope}')
                    new_lines.append(f'{nm} = {sec}:0x{addr:08X};{tail}')
                else:
                    extra = ' scope:local' if local else (' force_active' if mod == 'main' else ' scope:global')
                    new_lines.append(f'{nm} = {sec}:0x{addr:08X}; // type:object size:0x{z:X}{extra}')
            if block:
                skipped.append((name, sec, block)); continue
            if renames:
                text = pathlib.Path(src).read_text()
                for old, to in renames.items():
                    text = re.sub(rf'\b{re.escape(old)}\b', to, text)
                sources[src] = text
            old_idx = sorted(i for idxs in have.values() for i in idxs)
            old_text = [lines[i] for i in old_idx]
            if old_text == new_lines:
                continue
            region_edits = {}
            for v in sorted(matching_versions(src, name) & set(REGIONS)):
                rp = pathlib.Path(str(sp).replace(f'/{VERSION}/', f'/{v}/'))
                if not rp.exists() or not old_text:
                    continue
                cur = files.get(rp) or rp.read_text().split('\n')
                rl, why = mirror(cur, sec, old_text, new_lines)
                if why:
                    block = f'{v}: {why}'; break
                if rl != cur:
                    region_edits[rp] = rl
            if block:
                skipped.append((name, sec, block)); continue
            if old_idx:
                pos = old_idx[0]
                if old_idx != list(range(pos, pos + len(old_idx))):
                    skipped.append((name, sec, 'range lines not contiguous')); continue
            else:
                pos = next(i for i, l in enumerate(lines) if (m := LINE.match(l)) and m[2] == sec and int(m[3], 16) >= hi)
            lines[pos:pos + len(old_idx)] = new_lines
            files.update(region_edits)
            done.append((name, sec, len(old_idx), len(new_lines), *sorted(p.parts[1] for p in region_edits)))
    for d in done:
        print('SYNC', *d)
    for s in skipped:
        print('SKIP', *s)
    for p in sources:
        print('RENAME in', p)
    if a.apply:
        for p, lines in files.items():
            p.write_text('\n'.join(lines))
        for p, text in sources.items():
            pathlib.Path(p).write_text(text)


if __name__ == '__main__':
    main()
