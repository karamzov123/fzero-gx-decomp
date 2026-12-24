"""gotos.py FILE...: replaces gotos that stand for a structured statement.

goto to a label followed by `return x;`      -> return x;
goto to the step at the end of a loop        -> a for loop with that step, and continue
goto to an empty label at the end of a loop  -> continue
goto to the line after the loop              -> break
goto to the end of a void function           -> return;
if (c) goto a label further down its block   -> if (!c) { ... }
Kept only where the object code is the same in all three regions; a label without users goes too.
"""
import re
import sys

sys.path.insert(0, 'tools/consolidate')
from fold_temps import functions
from for_loops import close
from lab import Lab

R = ('GFZE01', 'GFZP01', 'GFZJ01')
NOTE = r'(?:\s*/\*[^\n]*?\*/)?'


def parent_loop(lines, i, a):
    """(first, last) line of the innermost loop around line i, unless a switch is closer."""
    for k in range(i - 1, a, -1):
        if lines[k].rstrip().endswith('{'):
            e = close(lines, k)
            if e is not None and e > i:
                if re.match(r'\s*(for|while|do)\b', lines[k]):
                    return k, e
                if re.match(r'\s*switch\b', lines[k]):
                    return None
    return None


FLIP = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}


def negate(c):
    m = re.fullmatch(r'([\w.\[\]>()-]+?) (==|!=|<=|>=|<|>) ([\w.-]+)', c)
    if m and m[1].count('(') == m[1].count(')') and not re.search(r'\.\d|\d\.', c):
        return f'{m[1]} {FLIP[m[2]]} {m[3]}'
    if re.fullmatch(r'![\w.>\[\]-]+(\([^()]*\))?', c):
        return c[1:]
    return '!' + c if re.fullmatch(r'\w+(\([^()]*\))?', c) else f'!({c})'


def skips(lines, lb, at, users, a):
    """The last goto of a label becomes an if around the lines it skips."""
    i = users[-1]
    if i > at:
        return
    m = re.match(r'(\s*)if \((.*)\) goto ' + lb + ';' + NOTE + '$', lines[i])
    s, e = i, i
    if not m and re.match(r'\s*goto ' + lb + ';' + NOTE + '$', lines[i]) and lines[i + 1].strip() == '}':
        s = i - 1
        while s > a and not lines[s].rstrip().endswith('{'):
            s -= 1
        m = re.match(r'(\s*)if \((.*)\) \{$', lines[s]); e = i + 1
        if any(x.strip() and not re.match(r'\s*/\*.*\*/$', x) for x in lines[s + 1:i]):
            return
    if not m:
        return
    body = lines[e + 1:at]; d = 0
    for l in body:
        d += l.count('{') - l.count('}')
        if d < 0:
            return
    if d:
        return
    body = ['    ' + l if l.strip() and not l.startswith('#') else l for l in body]
    rest = lines[at + 1:] if len(users) == 1 else lines[at:]
    yield lb, '\n'.join(lines[:s] + [f'{m[1]}if ({negate(m[2])}) {{'] + body + [m[1] + '}'] + rest)


def variants(t):
    lines = t.split('\n')
    for a, b in functions(lines):
        labels = {m[1]: i for i in range(a, b) if (m := re.match(r'\s*(\w+):' + NOTE + r'\s*;?$', lines[i])) and m[1] != 'default'}
        for lb, at in labels.items():
            users = [i for i in range(a, b) if re.search(r'\bgoto ' + lb + r';', lines[i])]
            if not users:
                continue
            n = at + 1
            while n < b and (not lines[n].strip() or re.match(r'\s*/\*[^\n]*\*/$', lines[n])):
                n += 1
            g = re.compile(r'goto ' + lb + ';' + NOTE)

            def put(stmt, keep=False, only=None, extra={}):
                x = list(lines)
                for i in users if only is None else only:
                    x[i] = g.sub(stmt, x[i])
                left = [i for i in users if only is not None and i not in only]
                if not left and not keep:
                    x[at] = None
                for i, v in extra.items():
                    x[i] = v
                return '\n'.join(v for v in x if v is not None)

            ret = re.match(r'\s*(return\b[^;]*;)', lines[n])
            if ret:
                yield lb, put(ret[1])
                continue
            if n == b and re.match(r'(static |inline |extern )*void\b(?! \*)', lines[a]):
                yield lb, put('return;')
            yield from skips(lines, lb, at, users, a)
            lo = [parent_loop(lines, i, a) for i in users]
            if all(lo) and len(set(lo)) == 1:
                s, e = lo[0]
                step = [lines[k].strip() for k in range(at + 1, e) if lines[k].strip()]
                m = re.match(r'(\s*)\} while \(--(\w+) (?:> 0|!= 0)?\)?;?$', lines[e]) or re.match(r'(\s*)\} while \(--(\w+)( > 0| != 0|)\);$', lines[e])
                if s < at < e and not step:
                    yield lb, put('continue;')
                elif s < at < e and m and all(re.match(r'\w+(\+\+| \+= \d+);$', x) for x in step):
                    v = m[2]
                    init = next((k for k in range(s - 1, max(a, s - 4), -1) if re.match(r'\s*' + v + r' = [^;]+;$', lines[k])), None)
                    if init:
                        for cmp_ in ('> 0', '!= 0'):
                            for order in (0, 1):
                                inc = [x[:-1] for x in step]; inc = inc + [v + '--'] if order else [v + '--'] + inc
                                x = {k: None for k in range(at + 1, e)}
                                x[init] = None
                                x[s] = f'{m[1]}for ({lines[init].strip()} {v} {cmp_}; {", ".join(inc)}) {{'; x[e] = m[1] + '}'
                                yield lb, put('continue;', extra=x)
                elif s < at < e and re.match(r'\s*\}$', lines[e]) and (w := re.match(r'(\s*)while \((.*)\) \{$', lines[s])) and step and all(re.match(r'(\w+(\+\+|--)|\w+ [-+]= [^;,]+);$', x) for x in step):
                    x = {k: None for k in range(at + 1, e)}
                    x[s] = f'{w[1]}for (; {w[2]}; {", ".join(q[:-1] for q in step)}) {{'
                    yield lb, put('continue;', extra=x)
                elif at > e and not any(x.strip() for x in lines[e + 1:at]):
                    yield lb, put('break;')


def run(path):
    L = Lab(path, R[:1]); full = Lab(path, R); t = L.text; n = 0; was = len(re.findall(r'\bgoto ', t)); bad = set()
    while True:
        c = {}
        for i, (lb, x) in enumerate(variants(t)):
            if x not in bad:
                c[i, lb] = x
        if not c:
            break
        res = dict(L.run(c, quiet=True)); ok = [k for k in c if res[k] == 'SAME' and full.try_(c[k]) == 'SAME']
        bad |= {c[k] for k in c if k not in ok}
        if ok:
            t = c[ok[0]]; n += 1; bad = set()
        else:
            break
    if n:
        open(path, 'w').write(t)
    if was:
        print(path, 'gotos', was, '->', len(re.findall(r'\bgoto ', t)), flush=True)


if __name__ == '__main__':
    for p in sys.argv[1:]:
        try:
            run(p)
        except Exception as e:
            print(p, 'SKIPPED:', type(e).__name__, str(e)[:80], flush=True)
