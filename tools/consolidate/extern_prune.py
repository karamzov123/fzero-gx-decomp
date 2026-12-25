#!/usr/bin/env python3
"""Remove file-scope `extern` declarations a C file does not need.

  extern_prune.py [--apply] [FILE...]     # default: every C file under src/

A declaration is redundant when the same name was declared earlier in the file, when a header the file includes declares it, or
when its first use comes after its definition. (decl_prune.py removes the ones nothing uses.) Lines inside #if blocks stay, and so
do lines with a comment. A removal is kept only when every region's object stays the same and the host compiler accepts the file as
before; when a batch fails it is halved until the declarations that matter are found. Those are evidence: MWCC saw another type.
Without --apply it only counts.
"""
import concurrent.futures as cf, functools, os, pathlib, re, subprocess, sys, tempfile
sys.path.insert(0, str(pathlib.Path(__file__).parent))

LINE = re.compile(r'^extern [^;{}"]*;[ \t]*$')
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def name_of(line):
    body = line[len('extern '):].rstrip().rstrip(';')
    m = re.search(r'\(\s*\*\s*(?:const\s+)?(\w+)\s*(?:\[[^\]]*\]\s*)*\)\s*\(', body) or re.search(r'(\w+)\s*\(', body)
    m = m or re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*$', body)
    return m and m[1]


def blank(t):
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S)


@functools.lru_cache(None)
def header_names(path):
    """Names declared extern (or as prototypes) by a header and the headers it includes."""
    out, seen, todo = set(), set(), [path]
    while todo:
        p = todo.pop()
        f = next((q for q in ('include/' + p, 'build/GFZE01/include/' + p) if os.path.exists(q)), None)
        if p in seen or not f: continue
        seen.add(p); t = open(f, errors='surrogateescape').read(); todo += INCLUDE.findall(t); t = blank(t)
        for m in re.finditer(r'(?m)^(?:extern )?(?!typedef|static|return|#)[A-Za-z_][^;{}#]*;', t):
            if m[0].startswith('extern') or '(' in m[0]:
                n = name_of(m[0] if m[0].startswith('extern ') else 'extern ' + m[0])
                if n: out.add(n)
    return frozenset(out)


def candidates(text):
    lines, clean = text.split('\n'), blank(text).split('\n')
    depth, seen, defined, used, out = 0, set(), set(), {}, []
    known = set().union(*[header_names(h) for h in INCLUDE.findall(text)] or [set()])
    level = 0
    decl = {}
    for i, c in enumerate(clean):
        s = c.strip()
        if s.startswith('#'):
            if re.match(r'#\s*if', s): depth += 1
            elif re.match(r'#\s*endif', s): depth -= 1
            continue
        if level == 0 and LINE.match(lines[i]) and depth == 0:
            n = name_of(lines[i])
            if n:
                if n in seen or n in known or n in defined: out.append(i)
                else: decl[n] = i
                seen.add(n)
                continue
        for n in re.findall(r'[A-Za-z_]\w*', c):
            if n in decl and n not in used:
                # the first other mention: a definition at file scope makes the declaration redundant
                define = level == 0 and re.match(r'(?!extern|static|typedef|return)[A-Za-z_][\w \*]*[ \*]' + n + r'\s*(?:\[|=|;|\()', c)
                proto = define and '(' in c and c.rstrip().endswith(';')
                used[n] = True
                if define and not proto and depth == 0: out.append(decl[n])
        if level == 0 and depth == 0:
            m = re.match(r'(?!extern|static|typedef|return)[A-Za-z_][\w \*]*?[ \*](\w+)\s*(?:\[[^\]]*\]\s*)*(?:__attribute__\(\([^;]*?\)\)\s*)?(=|;|\()', c)
            if m and not (m[2] == '(' and c.rstrip().endswith(';')): defined.add(m[1])
        level += c.count('{') - c.count('}')
    return sorted(set(out))


def without(text, drop):
    drop = set(drop)
    return '\n'.join(l for i, l in enumerate(text.split('\n')) if i not in drop)


def prune(path):
    import inert_census as ic, use_headers as uh
    text = open(path, errors='surrogateescape').read(); cand = candidates(text)
    if not cand: return path, 0, 0, None
    unit = ic.Unit(path, UNITS, PROFILES)
    unit.first = ['-i', str(ic.ROOT.resolve() / 'include')]  # the working tree's headers, also when they are newer than the region trees
    with tempfile.TemporaryDirectory() as td: base = unit.compile(text, td)
    if None in base.values(): return path, len(cand), 0, None
    host = len(uh.errors(path, text))

    def ok(drop):
        t = without(text, drop)
        with tempfile.TemporaryDirectory() as td: now = unit.compile(t, td)
        return None not in now.values() and not ic.compare(base, now) and len(uh.errors(path, t)) <= host

    good, todo = [], [cand]
    while todo:
        part = todo.pop()
        if ok(good + part): good += part
        elif len(part) > 1: todo += [part[len(part) // 2:], part[:len(part) // 2]]
    return path, len(cand), len(good), without(text, good) if good else None


def init():
    global UNITS, PROFILES
    import json, inert_census as ic
    UNITS = json.load(open('config/GFZE01/units.json')); PROFILES = ic.profiles()


if __name__ == '__main__':
    apply = '--apply' in sys.argv; files = [a for a in sys.argv[1:] if not a.startswith('--')]
    files = files or [f for f in subprocess.run(['git', 'ls-files', 'src/*.c'], capture_output=True, text=True).stdout.split()]
    files = [f for f in files if '\nextern ' in open(f, errors='surrogateescape').read()]
    total = kept = 0
    with cf.ProcessPoolExecutor(min(16, os.cpu_count()), initializer=init) as ex:
        for path, n, g, t in ex.map(prune, files):
            total += n; kept += g
            if n: print(f'{path}: {g} of {n} removed' if apply else f'{path}: {g} of {n} removable', flush=True)
            if t is not None and apply: open(path, 'w', errors='surrogateescape').write(t)
    print(f'{kept} of {total} redundant declarations in {len(files)} files')
