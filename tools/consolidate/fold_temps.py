"""fold_temps.py [--names REGEX] FILE...: folds one-use temporaries into the statement that uses them.

`t = a; t = 2.0f * t; x = t;` becomes `x = 2.0f * a;` where the object code stays the same in all three regions (the
comparison is the only judge: every fold is compiled). Only variables whose name matches REGEX are folded; the default is
the names the decompiler left (scratch_*, ftmp*, temp*, ...). Unread declarations of folded variables go too.
"""
import re
import sys

sys.path.insert(0, 'tools/consolidate')
from lab import Lab

R = ('GFZE01', 'GFZP01', 'GFZJ01')
NAMES = r'(scratch_\w+|f?tmp\w*|temp\w*|rand_\w+|\w+_or_\w+|call_\w+|\w+_result|v[0-9]+)'
REACH = 14  # lines a value may travel to its use; the object comparison decides whether the move is right
ASSIGN = re.compile(r'^(\s+)(\w+) = (.+);$')


def atom(e):
    e = e.strip()
    if re.fullmatch(r'[\w.>\-]+(\[\w+\])*', e) and '- ' not in e:
        return True
    m = re.match(r'(\w+)?\(', e)
    if not m:
        return False
    d = 0
    for i, c in enumerate(e[m.end() - 1:], m.end() - 1):
        d += (c == '(') - (c == ')')
        if d == 0:
            return i == len(e) - 1
    return False


def functions(lines):
    """(first, last) line of every function body, by brace depth: some bodies are not indented."""
    out, depth, start = [], 0, None
    comment = macro = False
    for i, l in enumerate(lines):
        macro, was = (macro or l.lstrip().startswith('#')) and l.rstrip().endswith('\\'), macro
        if was:
            continue
        c = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'|//.*|/\*.*?\*/', '', l)
        if comment:
            if '*/' not in c:
                continue
            c = c.split('*/', 1)[1]; comment = False
        if '/*' in c:
            c = c.split('/*', 1)[0]; comment = True
        if c.lstrip().startswith('#'):
            continue
        if depth == 0 and '{' in c:
            head = ' '.join(lines[max(0, i - 6):i + 1])
            head = re.split(r'[;}]', head[:head.rindex('{')])[-1]
            start = i if head.rstrip().endswith(')') or re.search(r'\)\s*(/\*.*)?$', head) else None
        depth += c.count('{') - c.count('}')
        if depth <= 0:
            if depth < 0:
                depth = 0
            if start is not None and '}' in c:
                out.append((start, i)); start = None
    return out


def candidates(t, names):
    lines = t.split('\n'); out = []
    for a, b in functions(lines):
        for i in range(a + 1, b - 1):
            m = ASSIGN.match(lines[i])
            if not m or not re.fullmatch(names, m[2]) or '//' in lines[i] or '/*' in lines[i]:
                continue
            v, e = m[2], m[3]
            j = i + 1
            use = re.compile(r'(?<![\w.>])' + v + r'\b')
            while j < b and j < i + REACH and not use.search(lines[j]):
                j += 1
            n = lines[j]
            if not use.search(n):
                continue
            if n.lstrip().startswith(('#', '}', 'for', 'while', 'do', 'case', 'else')) or '/*' in n:
                continue
            k = ASSIGN.match(n)
            same = bool(k and k[2] == v)
            body = k[3] if same else n
            if len(use.findall(body)) != 1 or re.search(r'&' + v + r'\b', n):
                continue
            if not same and re.match(r'\s*' + v + r'\s*[-+*/|&^]?=', n):
                continue
            if not same:
                rest = next((x for x in lines[j + 1:b] if use.search(x)), None)
                if rest and not (re.match(r'\s*' + v + r' = ', rest) and len(use.findall(rest)) == 1):
                    continue
            new = use.sub(lambda _: e if atom(e) else f'({e})', body)
            if same:
                new = f'{k[1]}{v} = {new};'
            out.append((i, j, new))
    return out


def apply(t, sel):
    lines = t.split('\n')
    for i, j, new in sorted(sel, reverse=True):
        lines[j] = new; del lines[i]
    return '\n'.join(lines)


def disjoint(c):
    out, last = [], -1
    for x in sorted(c):
        if x[0] > last:
            out.append(x); last = x[1]
    return out


def tidy(t):
    """Removes a pair of parentheses around a whole right side or around another pair."""
    def whole(m):
        e = m[3]
        return f'{m[1]}{m[2]} = {e[1:-1]};' if e.startswith('(') and atom(e) else m[0]
    out = []
    for l in t.split('\n'):
        # a pair directly inside another pair, outside strings and macros
        while '((' in l and '"' not in l and not l.lstrip().startswith(('#', '/', '*')):
            for m in re.finditer(r'\(\(', l):
                a = m.start(); ends = []; st = []
                for i in range(a, len(l)):
                    if l[i] == '(':
                        st.append(i)
                    elif l[i] == ')':
                        if not st:
                            break
                        o = st.pop()
                        if o in (a, a + 1):
                            ends.append(i)
                        if o == a:
                            break
                if len(ends) == 2 and ends[1] == ends[0] + 1 and not re.search(r'(__attribute__|if|while) ?$', l[:a]):
                    l = l[:a] + l[a + 1:ends[0]] + l[ends[1]:]
                    break
            else:
                break
        out.append(re.sub(r'^(\s+)([\w.>\-\[\]]+) ([-+*/]?=) (\(.+\));$',
                          lambda m: f'{m[1]}{m[2]} {m[3]} {m[4][1:-1]};' if atom(m[4]) else m[0], l))
    return '\n'.join(out)


def run(path, names):
    L = Lab(path, ('GFZE01',)); full = Lab(path, R); t = L.text; n = 0; bad = set()
    while True:
        c = [x for x in candidates(t, names) if (x[2], t.split('\n')[x[0]]) not in bad]
        c = disjoint(c)
        if not c:
            break
        res = dict(L.run({x: apply(t, [x]) for x in c}, quiet=True))
        good = [x for x in c if res[x] == 'SAME']
        src = t.split('\n'); bad |= {(x[2], src[x[0]]) for x in c if x not in good}
        if not good:
            continue
        x = apply(t, good)
        if L.try_(x) != 'SAME':
            x = t; done = []
            for g in good:
                y = apply(t, done + [g])
                if L.try_(y) == 'SAME':
                    done.append(g); x = y
                else:
                    bad.add((g[2], src[g[0]]))
            n += len(done)
        else:
            n += len(good)
        t = x
    if not n:
        print(path, 'nothing to fold'); return
    lines = t.split('\n'); drop = {}
    for a, b in functions(lines):
        text = '\n'.join(lines[a:b])
        for i in range(a, b):
            m = re.match(r'\s+[\w ]+?[ *](\w+);$', lines[i])
            if m and re.fullmatch(names, m[1]) and len(re.findall(r'\b' + m[1] + r'\b', text)) == 1:
                drop[i] = '\n'.join(lines[:i] + lines[i + 1:])
    ok = {i for i, r in L.run(drop, quiet=True) if r == 'SAME'} if drop else set()
    x = '\n'.join(l for i, l in enumerate(lines) if i not in ok)
    if L.try_(x) == 'SAME':
        t = x
    x = tidy(t)
    if L.try_(x) == 'SAME':
        t = x
    r = full.try_(t)
    if r == 'SAME':
        open(path, 'w').write(t)
    print(path, n, 'folds,', len(ok), 'declarations gone,', 'kept' if r == 'SAME' else 'REJECTED ' + r[:120], flush=True)


if __name__ == '__main__':
    a = sys.argv[1:]; names = NAMES
    if a and a[0] == '--names':
        names = a[1]; a = a[2:]
    for p in a:
        try:
            run(p, names)
        except Exception as e:  # no unit for the file (compiled only in one region or not at all), or no baseline
            print(p, 'SKIPPED:', type(e).__name__, str(e)[:80], flush=True)
