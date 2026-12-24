"""callbacks.py: gives callbacks that ignore their argument the parameter list of their callback type.

A `void f(void)` cast to TaskCallback is called through the wrong type, which some platforms trap on.
The function gets the type's parameters (unread) and the cast goes. A function that is also called
directly, as f(), is left alone. Every file that names a changed function is compared in three regions;
functions of a file that differs are taken back, and the rest is written.
"""
import concurrent.futures as cf
import multiprocessing as mp
import re
import subprocess
import sys

sys.path.insert(0, 'tools/consolidate')
from lab import Lab

R = ('GFZE01', 'GFZP01', 'GFZJ01')
TYPES = {  # callback type: (parameters, their types, return type)
    'EffectHandler': ('EffectObject *effect', 'EffectObject *', 'void'),
    'TaskCallback': ('void *context', 'void *', 'void'),
    'ARQCallback': ('u32 request', 'u32', 'void'),
    'RenderViewCallback': ('void *context', 'void *', 's32'),
    'FontVertexCallback': ('const FontDrawPacket *packet, FontVertex *vertices', 'const FontDrawPacket *, FontVertex *', 'void'),
}


def files():
    return subprocess.run("git ls-files 'src/rel/*.c' 'src/dol/*.c' 'include/*.h'", shell=True, capture_output=True, text=True).stdout.split()


def squash(s):
    return re.sub(r'\s*\*\s*', ' *', re.sub(r'\s+', ' ', s)).strip()


def shape(params):
    return ', '.join(squash(re.sub(r'(\*|\s)\w+$', r'\1', p.strip()) if re.search(r'[\w*]\s*\**\w+$', p.strip()) and p.strip() not in ('void',) and len(re.findall(r'\w+', p)) > 1 else p) for p in params.split(','))


def find(txt):
    """{function: (type, form)}; form 'void' needs parameters, 'same' only loses its cast."""
    out = {}
    names = {}
    for p, t in txt.items():
        for ty in TYPES:
            for m in re.finditer(r'\(' + ty + r'\)\s*&?(\w+)\b(?!\s*[(\[.]|->)', t):
                names.setdefault(m[1], set()).add(ty)
    for n, tys in names.items():
        if len(tys) != 1:
            continue
        ty = next(iter(tys)); forms = set(); called = False
        for t in txt.values():
            if n not in t:
                continue
            for m in re.finditer(r'(?m)^((?:extern |static |inline )*)(\w+) ' + n + r'\(([^;{}()]*)\)\s*[;{]', t):
                forms.add((m[2], shape(m[3]) if m[3].strip() else 'void'))
            u = re.sub(r'(?m)^(?:extern |static |inline )*\w+ ' + n + r'\(', '', t)
            called |= bool(re.search(r'(?<![\w.>])' + n + r'\s*\(', u))
        if len(forms) != 1:
            continue
        ret, sh = forms.pop()
        if ret != TYPES[ty][2]:
            continue
        if sh == 'void' and not called:
            out[n] = (ty, 'void')
        elif sh == shape(TYPES[ty][1]):
            out[n] = (ty, 'same')
    return out


def apply(t, fns):
    for n, (ty, form) in fns.items():
        if n not in t:
            continue
        if form == 'void':
            t = re.sub(r'(?m)^((?:extern |static |inline )*\w+ ' + n + r')\(\s*(?:void)?\s*\)(\s*[;{])', lambda m: m[1] + '(' + TYPES[ty][0] + ')' + m[2], t)
        t = re.sub(r'\(' + ty + r'\)\s*(&?' + n + r'\b)', r'\1', t)
    return t


def check(p):
    global NEW
    try:
        return p, Lab(p, R, True).try_(NEW[p])
    except Exception as e:
        return p, 'ERR ' + repr(e)[:60]


def main():
    global NEW
    txt = {p: open(p).read() for p in files()}; fns = find(txt)
    print(len(fns), 'functions,', sum(f[1] == 'void' for f in fns.values()), 'get parameters')
    while fns:
        NEW = {p: x for p, t in txt.items() if (x := apply(t, fns)) != t}
        for p, x in NEW.items():
            open(p, 'w').write(x if p.endswith('.h') else txt[p])
        units = [p for p in NEW if p.endswith('.c')]
        with cf.ProcessPoolExecutor(8, mp_context=mp.get_context('fork')) as ex:
            bad = {p: r for p, r in ex.map(check, units) if r != 'SAME'}
        if not bad:
            for p, x in NEW.items():
                open(p, 'w').write(x)
            print('written', len(NEW), 'files,', len(fns), 'functions'); return
        drop = set()
        for p, r in bad.items():
            here = {n for n in fns if re.search(r'\b' + n + r'\b', txt[p])}
            named = {n for n in here if n in r} or here
            print(p, r[:150].replace('\n', ' '), 'drops', len(named)); drop |= named
        for n in drop:
            fns.pop(n)
        for p in NEW:
            open(p, 'w').write(txt[p])
    print('nothing left')


if __name__ == '__main__':
    main()
