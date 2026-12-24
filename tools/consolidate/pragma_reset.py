"""Make every block's optimizer pragmas self-contained before a TU compiles whole.

A block that sets `#pragma KIND off` (or on, or N) without a matching `#pragma KIND reset` leaks
the setting into every later block of the same compile.  Each function builds as its own unit
today, so the leak is invisible until the TU collapses (it cost live_camera_init_rival_shot its `fmadds` in
live_camera.c).  For each unit this walks its blocks in compile order, tracking a stack of settings
per pragma kind (`reset` pops one), and rewrites the blocks so that:

  - every block ends with a `#pragma KIND reset` for each setting it leaves pushed, and
  - a later block of the same unit that inherited a leaked setting states it at its start
    (the leak was load-bearing there; now the steering is visible on the function it steers).

Each block then starts and ends at the prologue's state, and the compiled code of every unit is
unchanged by construction; `--apply` still checks each rewritten unit (GFZE01) with unitcmp.py.
Prologue pragmas are TU-wide build settings and are left alone.  `#pragma push`/`pop` save and
restore the whole state; a unit with a block that pushes without popping is reported and skipped.
A `reset` that pops nothing the block pushed (an orphan: a no-op per function, but whole-TU it
would pop a prologue setting) is removed unless the prologue sets that kind.
Without FILE arguments, files with uncommitted changes are skipped.

Usage: pragma_reset.py [--apply] [FILE...]   (default: every block-format file under src/)"""
import sys, re, json, pathlib, subprocess
sys.path.insert(0, 'tools')
from fzgx import tufile

PRAGMA = re.compile(r'^[ \t]*#pragma[ \t]+(\w+)(?:[ \t]+(\S+))?[^\n]*$', re.M)
SKIP = {'section', 'once', 'pack', 'options', 'mark', 'warning'}


def settings(body):
    return [(k, v) for k, v in PRAGMA.findall(body) if k not in SKIP and (v or k in ('push', 'pop'))]


def walk(stack, body):
    """apply a block's setters/resets to a {kind: [values]} stack (in place); `push` saves the
    whole state and `pop` restores it (saved states live under the key None)"""
    for k, v in settings(body):
        if k == 'push':
            stack.setdefault(None, []).append({x: list(y) for x, y in stack.items() if x is not None})
        elif k == 'pop':
            if stack.get(None):
                saved = stack[None].pop()
                for x in [x for x in stack if x is not None]:
                    del stack[x]
                stack.update(saved)
        elif v == 'reset':
            if stack.get(k):
                stack[k].pop()
        else:
            stack.setdefault(k, []).append(v)


def levels(stack):
    return [(k, v) for k, vs in stack.items() if k is not None for v in vs]


def orphans(body, inherited):
    """line offsets of `#pragma KIND reset` lines that pop nothing the block (or what it inherits) pushed"""
    stack = {}
    walk(stack, ''.join(f'#pragma {k} {v}\n' for k, v in inherited))
    out = []
    for m in PRAGMA.finditer(body):
        k, v = m.groups()
        if k in SKIP or not (v or k in ('push', 'pop')):
            continue
        if v == 'reset' and k not in ('push', 'pop') and not stack.get(k):
            out.append(m.start())
        walk(stack, m.group(0) + '\n')
    return out


def plan(tf, names):
    """{block: (prefix_lines, suffix_lines)} for one unit's blocks in compile order"""
    blocks = [tf.get(n) for n in names]
    if any(b is None for b in blocks):
        return {}, None
    if any(re.search(r'#pragma\s+push\b', b.body) and not re.search(r'#pragma\s+pop\b', b.body) for b in blocks):
        return {}, 'push without pop in the same block'
    stack = {}
    out = {}
    for b in blocks:
        inherited = levels(stack)
        local = {}
        walk(local, ''.join(f'#pragma {k} {v}\n' for k, v in inherited) + b.body)
        leaked = levels(local)
        if inherited or leaked or orphans(b.body, inherited):
            out[b.name] = ([f'#pragma {k} {v}' for k, v in inherited],
                           [f'#pragma {k} reset' for k, v in reversed(leaked)])
        stack = local
    return out, None


def splice(text, name, pre, post, keep=()):
    """insert PRE right after the block's begin marker and POST right before its end marker;
    nothing else in the file changes"""
    b = re.search(r'^/\* fzgx:begin ' + name + r'\b[^\n]*\*/[ \t]*\n', text, re.M)
    e = re.compile(r'^/\* fzgx:end ' + name + r' \*/', re.M).search(text, b.end())
    body = text[b.end():e.start()]
    inherited = [tuple(x.split()[1:3]) for x in pre]
    for off in reversed(orphans(body, inherited)):
        line = body[off:body.index('\n', off) + 1]
        if line.split()[1] not in keep:
            body = body[:off] + body[off + len(line):]
    core = body.rstrip('\n')
    out = ''.join(x + '\n' for x in pre) + core + ''.join('\n' + x for x in post) + body[len(core):]
    return text[:b.end()] + out + text[e.start():]


def files(args):
    if args:
        return [pathlib.Path(a) for a in args]
    return sorted(p for p in pathlib.Path('src').rglob('*.c') if '/* fzgx:begin ' in p.read_text(errors='replace'))


def main():
    apply = '--apply' in sys.argv
    units = json.load(open('config/GFZE01/units.json'))
    changed = []
    dirty = set(subprocess.run(['git', 'diff', '--name-only', 'HEAD'], capture_output=True, text=True).stdout.split())
    named = [a for a in sys.argv[1:] if a != '--apply']
    for path in files(named):
        rel = str(path.relative_to('src'))
        if str(path) in dirty and not named:
            print(f'SKIP {rel}: uncommitted changes')
            continue
        tf = tufile.parse(path.read_text())
        groups = [u['symbols'] for u in units if not u.get('data') and u.get('tu') == rel]
        if not groups and any(u['source'] == rel and not u.get('tu') for u in units):
            groups = [[b.name for b in tf.blocks]]
        seen = {n for g in groups for n in g}
        groups += [[b.name] for b in tf.blocks if b.name not in seen]
        edits = {}
        for g in groups:
            p, why = plan(tf, g)
            if why:
                if any(settings(b.body) for b in map(tf.get, g) if b):
                    print(f'SKIP {rel} {g[0]}..: {why}')
                continue
            edits.update(p)
        if not edits:
            continue
        text = path.read_text()
        for name, (pre, post) in edits.items():
            tag = ('inherits ' + ', '.join(x[8:] for x in pre) + '; ' if pre else '') + ('resets ' + ', '.join(x[8:-6] for x in post) if post else '')
            tag += ' drops orphan reset(s)' * bool(orphans(tf.get(name).body, [tuple(x.split()[1:3]) for x in pre]))
            print(f'{rel} {name}: {tag}')
            text = splice(text, name, pre, post, {k for k, _ in settings(tf.prologue)})
        if apply:
            path.write_text(text)
            changed.append(str(path))
    if apply and changed:
        r = subprocess.run([sys.executable, 'tools/consolidate/unitcmp.py'] + changed)
        sys.exit(r.returncode)


if __name__ == '__main__':
    main()
