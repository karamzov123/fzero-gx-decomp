"""reindent.py FILE...: indents functions whose body is written against the left margin.

Whitespace only: every line keeps its text. A function is touched when a third of its lines start at
column 0. Kept only where the object code is the same in all three regions.
"""
import re
import sys

sys.path.insert(0, 'tools/consolidate')
from fold_temps import functions
from lab import Lab


def strip(l):
    """The line without strings and comments, for counting brackets."""
    l = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', '0', l)
    return re.sub(r'/\*.*?\*/|//.*', '', l)


def indent(body):
    out, depth, paren, hang, comment, macro, switches = [], 0, 0, 0, False, False, []
    for l in body:
        s = l.strip()
        if macro or s.startswith('#') or not s:
            out.append(l.rstrip()); macro = (macro or s.startswith('#')) and l.rstrip().endswith('\\'); continue
        if comment:
            out.append('    ' * depth + ' ' + s); comment = '*/' not in s; continue
        c = strip(s)
        if '/*' in c:
            comment = '*/' not in c; c = c[:c.index('/*')]
        lead = len(re.match(r'[}\s]*', c)[0].replace(' ', ''))
        d = depth - lead
        label = re.match(r'(case\b.*:|default\s*:|\w+\s*:(?!:))', c) and '?' not in c.split(':')[0]
        extra = 1 if paren > 0 or (hang and not c.startswith('{')) else 0
        out.append('    ' * max(0, d + (-1 if label and d > 0 and not extra else extra + (hang - 1 if extra and hang > 1 and paren <= 0 else 0))) + s)
        depth += c.count('{') - c.count('}')
        paren += c.count('(') - c.count(')')
        c = c.strip()
        if not c:
            continue
        if paren > 0:
            continue
        if re.match(r'(\}\s*)?(else\s+)?(if|for|while)\b.*\)$', c) or re.match(r'(\}\s*)?else$|do$', c):
            hang += 1
        elif c[-1] in ';}{:':
            hang = 0
        else:
            hang = hang or 1
    return out, depth == 0


def run(path):
    L = Lab(path, ('GFZE01', 'GFZP01', 'GFZJ01')); lines = L.text.split('\n'); n = 0
    for a, b in reversed(functions(lines)):
        o = next((i for i in range(a, b) if '{' in lines[i]), a)
        body = [l for l in lines[o + 1:b] if l.strip() and not l.startswith('#')]
        if len(body) < 2 or sum(not l[0].isspace() for l in body) * 3 < len(body):
            continue
        new, ok = indent(['{'] + lines[o + 1:b + 1])
        if ok:
            lines[o + 1:b + 1] = new[1:]; n += 1
    t = '\n'.join(lines)
    if n and re.sub(r'\s+', '', t) == re.sub(r'\s+', '', L.text):
        r = L.try_(t)
        print(path, n, 'functions', r[:80], flush=True)
        if r == 'SAME':
            open(path, 'w').write(t)


if __name__ == '__main__':
    for p in sys.argv[1:]:
        try:
            run(p)
        except Exception as e:
            print(p, 'SKIPPED:', type(e).__name__, str(e)[:80], flush=True)
