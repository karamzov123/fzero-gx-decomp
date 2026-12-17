"""Give scalar globals one declaration in a header and drop every file's private extern (R5).

  unify_scalar.py HEADER [--apply | OUTDIR] SYMBOL:TYPE [SYMBOL:TYPE ...] [--cast FILE ...] [--files FILE ...]

Every file under src/ that declares SYMBOL with `extern` (or --files) gets `#include "HEADER"` in place of its
first private extern line (others blanked; line numbers do not move). Files whose old type differs from TYPE keep
their old reading: with --cast FILE, every rvalue use of SYMBOL in FILE becomes `(OLDTYPE)SYMBOL` (stores,
increments and address-of stay bare). Without --cast the use is left as it is; check with tryfile.py and pass
--cast for the files whose code changed. Array spellings (`T X[]`) and pointer types are reported and skipped.
With --apply, writes modified files in place; otherwise candidates go to OUTDIR/<path with / as _>.
"""
import re, sys, pathlib

# `&` that takes an address: after an opening bracket, comma, operator, cast to pointer or return
ADDR = re.compile(r'(?:^|[(,=!?:;{}\[]|\*\s*\)|\breturn)\s*&\s*$')


def main(argv):
    hdr = argv[0]
    apply_in_place = False
    if argv[1] == '--apply':
        apply_in_place = True
        outdir = None
        rest = argv[2:]
    else:
        outdir = argv[1]
        rest = argv[2:]
    syms, cast, files, mode = {}, set(), [], None
    for a in rest:
        if a == '--apply': apply_in_place = True; continue
        if a in ('--cast', '--files'): mode = a; continue
        if mode == '--cast': cast.add(a)
        elif mode == '--files': files.append(a)
        else:
            s, t = a.split(':', 1); syms[s] = t
    inc = f'#include "{hdr[len("include/"):] if hdr.startswith("include/") else hdr}"'
    targets = files or sorted({str(p) for s in syms for p in pathlib.Path('src').rglob('*.c')
                               if re.search(r'^[ \t]*extern\b[^;\n]*\b' + s + r'\b', p.read_text(errors='replace'), re.M)})
    for path in targets:
        t = pathlib.Path(path).read_text(errors='replace'); t0 = t
        report = []
        # the include goes on the earliest private extern line outside any #if
        depth, spots = 0, []
        for k, line in enumerate(t.split('\n')):
            if re.match(r'\s*#\s*if', line): depth += 1
            elif re.match(r'\s*#\s*endif', line): depth -= 1
            elif re.match(r'[ \t]*extern\s+[^;(]*\b(' + '|'.join(syms) + r')\b\s*(\[\s*1?\s*\])?\s*;', line):
                spots.append((depth, k))
        top = [k for d, k in spots if d == 0]
        spots = top[:1] or [k for d, k in spots]   # inside #if only: every guarded spot gets the (guarded) header
        olds_of = {s: {re.sub(r'\s+', ' ', m.group(1)).strip() + (' []' if m.group(2) and not re.match(r'\[\s*1?\s*\]', m.group(2)) else '')
                       for m in re.finditer(r'^[ \t]*extern\s+([^;\n]*?)\b' + s + r'\b\s*(\[[^\]]*\])?\s*;', t, re.M)}
                   for s in syms}
        arr_of = {s: bool(re.search(r'^[ \t]*extern\s+[^;\n]*\b' + s + r'\s*\[\s*1?\s*\]\s*;', t, re.M)) for s in syms}
        if spots:
            L = t.split('\n')
            for k in spots: L[k] = inc + '\0'
            t = '\n'.join(L)
        first = False
        for s, ty in syms.items():
            # a one-element array spelling is the scalar
            uses = re.findall(r'(?<![\w.>])' + s + r'\b(\s*\[[^\]]*\])?', t)
            m1 = arr_of[s] and \
                 all(re.match(r'\s*\[\s*[01]?\s*\]$', u) for u in uses if u)
            if m1:
                t = re.sub(r'\b' + s + r'\s*\[\s*1?\s*\]', s, t)
                t = re.sub(r'(?<![\w.>])' + s + r'\s*\[\s*0\s*\]', s, t)
            ms = list(re.finditer(r'^[ \t]*extern\s+([^;\n]*?)\b' + s + r'\b\s*(\[[^\]]*\])?\s*;[^\n]*$', t, re.M))
            olds = olds_of[s]
            if not olds: continue
            bad = [o for o in olds if o.endswith('[]') or '*' in o]
            if bad: report.append(f'{s}: skipped, declared {bad}'); continue
            for i, m in reversed(list(enumerate(ms))):
                keep = first and i == 0 and inc not in t
                t = t[:m.start()] + (inc if keep else '') + t[m.end():]
            first = first and inc not in t
            old = sorted(olds)[0]
            if old != ty and path in cast:
                def rv(m):
                    pre = t2[max(0, m.start() - 12):m.start()]
                    post = t2[m.end():m.end() + 3]
                    if ADDR.search(pre):
                        return m.group(0)
                    if re.search(r'(\+\+|--)\s*$', pre) or re.match(r'\s*(=[^=]|\+\+|--|[-+*/|&^]=|<<=|>>=)', post):
                        return m.group(0)
                    return f'(({old}){s})'
                t2 = t
                t = re.sub(r'(?<![\w.>])' + s + r'\b', rv, t2)
                t = t.replace(f'#include (({old}){s})', f'#include {s}')
                def ad(m, t3=None):
                    pre = t[max(0, m.start() - 12):m.start()]
                    if not ADDR.search(pre + '&'): return m.group(0)      # bitwise and
                    if re.search(r'\*\s*\)\s*$', pre): return m.group(0)  # already cast to another pointer
                    return f'({old} *)&{s}'
                t = re.sub(r'&\s*' + s + r'\b', ad, t)
            elif old != ty:
                report.append(f'{s}: was {old}, now {ty} (uses unchanged)')
        t = t.replace(inc + '\0', inc)
        if t == t0: continue
        assert t.count('\n') == t0.count('\n'), path
        if apply_in_place:
            pathlib.Path(path).write_text(t)
        else:
            out = pathlib.Path(outdir) / path.replace('/', '_')
            out.write_text(t)
        print(path + ('  ' + '; '.join(report) if report else ''))


if __name__ == '__main__':
    main(sys.argv[1:])
