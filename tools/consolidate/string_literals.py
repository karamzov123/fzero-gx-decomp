"""Put named string objects back where they are used, as plain literals.

  uv run python tools/consolidate/string_literals.py [--uses N] [--write] FILE ...

A decompiled table often reads `char *names[2] = {str_a, str_b};` with `char str_a[8] = "A";` above it. When the original
wrote the literals in the table, the compiler emits the same bytes at the same places. Initializers and functions
that use such objects are tested in all three regions, from the end of the file; equal means the same sections, the same relocations
(type and final target, whatever the target is called) and the same remaining symbols. Names another file reads stay;
a header that only declares one loses the declaration.
Run it after a gate: the region trees must hold this tree's headers."""
import concurrent.futures as cf, pathlib, re, subprocess, sys, tempfile
sys.path[:0] = ['tools/consolidate', 'tools']
import json, inert_census as ic, objsig

DEF = re.compile(r'^(?:static )?(?:const )?(?:char|u8) (\w+)\[\w*\](?: __attribute__\(\([^\n]*?\)\))? ?=\s*'
                 r'((?:"(?:[^"\\\n]|\\.)*"\s*)+);[^\n]*\n', re.M)


def resolved(sg, gone):
    """The signature with every relocation against its final place instead of a name."""
    loc = {n: (s, v) for n, s, v, _, _ in sg['defs']}
    rel = {k: sorted((o, t, *((loc[n][0], loc[n][1] + a) if n in loc else (n, a))) for o, t, n, a in r)
           for k, r in sg['relocs'].items()}
    defs = {(n, s, v, b) for n, s, v, z, b in sg['defs'] if n not in gone and not re.match(r'@\d+$', n) and '$' not in n}
    return sg['sections'], rel, defs


def same(a, b, gone):
    return all(b.get(v) is not None and resolved(a[v], gone) == resolved(b[v], gone) for v in a)


def spans(t):
    """Top-level statements that can hold a use: initializers and functions."""
    out, at, start = [], 0, None
    for line in t.splitlines(True):
        if start is None and re.match(r'(?!typedef|extern)[A-Za-z{]', line):
            if re.search(r'= *\{.*\};', line): out.append((at, at + len(line)))
            elif re.search(r'\{\s*(?:/\*.*\*/)?$|= *\{', line): start = at
        elif start is not None and line[0] == '}':
            out.append((start, at + len(line))); start = None
        at += len(line)
    return out


def literal(s):
    s = re.sub(r'(?:\\000|\\0(?![0-7]))+"\s*$', '"', s.strip())
    return s


def edit(t, names, defs):
    for n in names:
        m = defs[n]
        t = t.replace(m[0], '', 1)
        t = re.sub(r'^extern [^\n;]*\b' + n + r'\b[^\n;]*;[^\n]*\n', '', t, flags=re.M)
        lit = literal(m[2])
        t = re.sub(r'(?:\(char \*\) ?)?&?(?<!\w)' + n + r'\b(?:\[0\])?', lambda _: lit, t)
    return t


def groups(path, t, limit):
    defs, count = {}, {}
    for m in DEF.finditer(t):
        count[m[1]] = count.get(m[1], 0) + 1
        defs[m[1]] = m
    text = subprocess.run(['git', 'grep', '-h', '-I', '-v', '-P', r'^extern [^;(]*;|^//', '--', 'include', 'src',
                           f':!{path}'], capture_output=True, text=True, errors='replace').stdout
    other = set(re.findall(r'\w+', text))
    sp, own, g = spans(t), {}, []
    for n, m in defs.items():
        if count[n] > 1 or n in other or re.search(r'sizeof ?\(? ?' + n + r'\b', t): continue
        ext = [(x.start(), x.end()) for x in re.finditer(r'^extern [^\n;]*\b' + n + r'\b[^\n;]*;', t, re.M)]
        us = [u.start() for u in re.finditer(r'\b' + n + r'\b', t)
              if not m.start() <= u.start() < m.end() and not any(a <= u.start() < b for a, b in ext)]
        if not 0 < len(us) <= limit or (len(us) > 1 and len(m[2]) > 60): continue
        w = {next((i for i, (a, b) in enumerate(sp) if a <= u < b), None) for u in us}
        if None in w: continue
        own[n] = w
    seen = {}
    for n, w in own.items():  # names that share a statement are tested together
        hit = [x for x in g if x[1] & w]
        new = ([n], set(w))
        for x in hit: new[0].extend(x[0]); new[1].update(x[1]); g.remove(x)
        g.append(new)
    return defs, g, sp


def run(path, limit, write, units, prof):
    t = pathlib.Path(path).read_text(errors='surrogateescape')
    defs, g, sp = groups(path, t, limit)
    if not g: return f'{path}: nothing to test'
    U = ic.Unit(path, units, prof)

    def comp(x):
        with tempfile.TemporaryDirectory() as td: return U.compile(x, td)
    base = comp(t)
    if None in base.values(): return f'{path}: does not compile as it is'
    g.sort(key=lambda x: -max(x[1]))

    def ok(gs):
        names = [n for x in gs for n in x[0]]
        return same(base, comp(edit(t, names, defs)), set(names))
    # A literal is emitted where it is used, after every object above it: strings settle from the end of the file. Try
    # each statement together with those already accepted, eight steps ahead at a time, until a pass adds nothing.
    keep, rest = [], g
    with cf.ThreadPoolExecutor(8) as e:
        if ok(g): keep, rest = g, []
        while rest:
            added, i, left = False, 0, []
            while i < len(rest):
                w = rest[i:i + 8]
                runs = list(e.map(ok, [keep + w[:k + 1] for k in range(len(w))]))
                n = max((k + 1 for k, r in enumerate(runs) if r), default=0)
                if n: keep = keep + w[:n]; added = True; i += n
                else: left.append(rest[i]); i += 1
            if not added: break
            rest = left
    names = [n for x in keep for n in x[0]]
    if write and names:
        pathlib.Path(path).write_text(edit(t, names, defs), errors='surrogateescape')
        for h in pathlib.Path('include').rglob('*.h'):  # their declarations go too
            x = h.read_text(errors='surrogateescape')
            y = re.sub(r'(?:^// (\w+): [^\n]*\n)?^extern [^\n;(]*?\b(\w+)\[\w*\];[^\n]*\n',
                       lambda m: '' if m[2] in names and m[1] in (None, m[2]) else m[0], x, flags=re.M)
            if x != y: h.write_text(y, errors='surrogateescape')
    return f'{path}: {len(names)} of {sum(len(x[0]) for x in g)} strings, {len(keep)} of {len(g)} statements'


if __name__ == '__main__':
    a = sys.argv[1:]; w = '--write' in a; lim = 1
    if '--uses' in a: i = a.index('--uses'); lim = int(a[i + 1]); del a[i:i + 2]
    U, P = json.load(open('config/GFZE01/units.json')), ic.profiles()
    for f in [x for x in a if x != '--write']: print(run(f, lim, w, U, P), flush=True)
