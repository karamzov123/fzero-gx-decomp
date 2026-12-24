"""Settle functions that callers declare in another way than the header: find the one prototype that everybody accepts.

  settle_protos.py [--apply] [--jobs N] [NAME...]

Candidates are the prototypes that callers wrote by hand. One is taken when the definition's file, every file that declares the
function by hand and every file that gets it from the header keep their objects in all regions with it, and pass the C11 host check;
the hand-written copies then say the same as the header, and use_headers.py can replace them. Types that say less than the definition's are not candidates, and library headers do not change.
Otherwise nothing changes and the pair stays as evidence.
"""
import collections, concurrent.futures as cf, os, pathlib, re, subprocess, sys
sys.path[:0] = [str(pathlib.Path(__file__).parent), 'tools']
import use_headers as H
from lab import Lab

SIG = r'(?m)^(?:extern )?((?:const |struct |unsigned |signed )*\w[\w ]*[ *]+)NAME\(([^;{}]*)\);[^\n]*\n'


def params(s):
    return [p.strip() for p in re.split(r',(?![^()]*\))', re.sub(r'\s+', ' ', s).strip())]


def bare(p):
    """a parameter's type without its name"""
    if '(' in p or p in ('void', '...'): return p
    m = re.match(r'(.*?[ *])(\w+)((?:\[\w*\])*)$', p)
    if m and m[2] not in ('int', 'char', 'short', 'long', 'float', 'double') and m[1].strip() not in ('const', 'struct', 'unsigned', 'signed', ''):
        p = m[1] + '*' * bool(m[3])
    return re.sub(r'\s*\*', ' *', p).strip()


def named(proto, names):
    """proto's types with the definition's parameter names"""
    ts = [bare(p) for p in params(proto)]
    if len(ts) != len(names) or any((n is None) != (t in ('void', '...')) for t, n in zip(ts, names)) or any('(' in t or '[' in t for t in ts): return None
    return ', '.join(t if n is None else t + ('' if t.endswith('*') else ' ') + n for t, n in zip(ts, names))


def weaker(new, old):
    """whether the type new says less than old: a pointer to nothing in particular, a lost const, a number for an enum"""
    n, o = bare(new), bare(old); num = r'(?:const )?(?:[us](?:8|16|32)|int|long|short|char|unsigned int|signed char|void)$'
    if '*' in o and '*' not in n or 'const' in o and 'const' not in n: return True
    if '*' in o: return bool(re.match(r'(?:const )?void \*$', n)) and not re.match(r'(?:const )?void \*$', o)
    return bool(re.match(num, n)) and not re.match(num, o)


def settle(a):
    name, dfile, hfile, users = a
    pat = SIG.replace('NAME', name); text = {f: open(f, errors='replace').read() for f in {dfile, hfile, *users}}
    d = re.search(r'(?m)^(?!asm )((?:const |struct )*\w[\w ]*[ *]+)' + name + r'\(([^;{}]*)\)(\s*\{)', text[dfile]); h = re.search(pat, text[hfile])
    if not d or not h or '#' in d[2] or '/*' in d[2]: return name, 'no plain definition', {}
    ps = params(d[2]); names = [None if p in ('void', '...') else (re.search(r'(\w+)(?:\[\w*\])*$', p) or [0, None])[1] for p in ps]
    hand = {f: re.search(pat, H.strip(text[f])) for f in users}; hand = {f: m for f, m in hand.items() if m}
    cands = collections.Counter((re.sub(r'\s+', ' ', m[1]).strip(), named(m[2], names)) for m in hand.values()); why = 'no candidate'
    ret = d[1].strip()
    if re.match(r'include/(?:dolphin|msl)/', hfile): return name, 'a library header', {}
    mix = {(r, s) for r, s in cands if s} | {(ret, s) for r, s in cands if s} | {(r, ', '.join(ps)) for r, s in cands}
    labs = {}
    for r, s in sorted(mix, key=lambda c: -cands[c]):
        if '#' in s or (r == ret and params(s) == ps): continue
        if weaker(r + ' x', ret + ' x') or any(weaker(x, y) for x, y in zip(params(s), ps)): why = 'only weaker types'; continue
        j = lambda x: x + ('' if x.endswith('*') else ' ')
        new = dict(text); line = 'extern ' + j(r) + name + '(' + s + ');\n'
        own = re.sub(pat, lambda m: line, text[dfile])
        new[dfile] = re.sub(re.escape(d[0]), lambda m: j(r) + name + '(' + s + ')' + d[3], own, count=1)
        new[hfile] = text[hfile][:h.start()] + j(r) + name + '(' + s + ');\n' + text[hfile][h.end():]
        for f, m in hand.items():
            if f != dfile: new[f] = text[f][:m.start()] + line + text[f][m.end():]
        bad = trial(new, hfile, labs, name)
        if not bad: return name, 'settled', {f: t for f, t in new.items() if t != text[f]}
        why = bad
    return name, why, {}


def trial(new, hfile, labs, name):
    """'' when every changed C file passes with the changed header, else the first failure"""
    import tempfile
    with tempfile.TemporaryDirectory() as td:
        o = pathlib.Path(td, hfile[len('include/'):]); o.parent.mkdir(parents=True); o.write_text(new[hfile])
        for f, t in new.items():
            if not f.endswith('.c'): continue
            r = subprocess.run(['gcc', '-std=c11', '-fsyntax-only', '-DBUILD_VERSION=0', '-DVERSION_GFZE01', f'-I{td}', '-Iinclude',
                                '-Ibuild/r2/GFZE01/build/GFZE01/include', '-Ibuild/hostc', f'-I{os.path.dirname(f)}', '-xc', '-'], input=t, capture_output=True, text=True)
            e = [l for l in r.stderr.split('\n') if ' error: ' in l]
            if e: return f'{f[4:]}: ' + e[0].split(' error: ')[1][:110]
        for f, t in new.items():
            if not f.endswith('.c'): continue
            if f not in labs:
                try: labs[f] = Lab(f, H.R, True)
                except Exception: return f'{f[4:]}: no baseline'
            L = labs[f]; keep = L.U.first; L.U.first = ['-i', td] + keep
            r = L.try_(t); L.U.first = keep
            if r != 'SAME': return f'{f[4:]}: {r[:70]}'
    return ''


def main():
    av = sys.argv[1:]; jobs = int(av[av.index('--jobs') + 1]) if '--jobs' in av else 6
    if '--jobs' in av: del av[av.index('--jobs'):av.index('--jobs') + 2]
    fs, defs, hdr = H.tables(); want = {a for a in av if not a.startswith('--')}; users = collections.defaultdict(set)
    call = collections.defaultdict(set)
    for f in fs:
        t = H.strip(open(f, errors='replace').read())
        for m in re.finditer(SIG.replace('NAME', r'(\w+)'), t):
            if m[2] in hdr and m[2] in defs: users[m[2]].add(f)
        for n in set(re.findall(r'\b(\w+)\s*\(', t)): call[n].add(f)
    work = [(n, defs[n], H.owner(n, defs, hdr), sorted(u | call[n])) for n, u in sorted(users.items(), key=lambda x: -len(x[1]))
            if u - {defs[n]} and len(hdr[n]) == 1 and (not want or n in want)]
    print(len(work), 'functions with hand-written copies'); done = 0; touched = set()
    with cf.ProcessPoolExecutor(jobs) as e:
        for n, why, new in e.map(settle, work):
            if new and touched & set(new): why = 'settled, but another change came first: run again'
            elif new:
                done += 1; touched |= set(new)
                if '--apply' in av:
                    for f, t in new.items(): open(f, 'w').write(t)
            print(n, why, flush=True)
    print('settled', done)


if __name__ == '__main__': main()
