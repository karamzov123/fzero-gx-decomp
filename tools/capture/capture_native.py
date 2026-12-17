"""Native GC/1.3.2 allocator capture: run mwcceppc.exe under wibo inside host GDB (no VM).

  uv run python tools/capture/capture_native.py SRC FUNC [--variants VF.py NAME] [--out DIR] [--region GFZE01]
  uv run python tools/capture/capture_native.py --report DIR

SRC is a source file under src/ (a TU file or a per-function file); FUNC is the function to capture.
The unit's exact build.ninja compiler and flags are used. With --variants, VF.py is a tvs-style
variant file (BASE_EDITS + VARIANTS[NAME] applied to HEAD's text). The capture writes, per
allocation of FUNC: allocator-NNNN.json (PCode with virtual registers), coloring-NNNN-gpr-AA-
{before,after}.json (interference graph, simplify order, colors) and pcode-NNNN-final.json.
The report prints every GPR web: vreg, C name, degree, uses, simplify position and final color,
in coloring order (highest number first), with the first instruction that defines it.
Only GC/1.3.2 addresses are known (mwcc132_snapshot.py).
"""
import argparse, json, pathlib, runpy, shlex, subprocess, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools' / 'consolidate')); sys.path.insert(0, str(ROOT / 'tools'))
HERE = pathlib.Path(__file__).resolve().parent


def unit_source(src, func, variants=None, name=None):
    import devprobe as d, pragma_prune as pp
    units = json.load(open(ROOT / 'config/GFZE01/units.json'))
    u = next(u for u in pp.units_of(src, units) if func in u['symbols'])
    key = f"build/GFZE01/gen/{u['source']}" if u.get('tu') else f"src/{u['source']}"
    mv, cf = d.ninja_units()[key]
    if variants:
        text = subprocess.run(['git', 'show', f'HEAD:{src}'], capture_output=True, text=True, cwd=ROOT).stdout
        V = runpy.run_path(variants)
        for old, new in V.get('BASE_EDITS', []) + V['VARIANTS'][name]:
            if text.count(old) != 1:
                raise SystemExit(f'edit occurs {text.count(old)}x: {old[:60]!r}')
            text = text.replace(old, new)
    else:
        text = (ROOT / src).read_text()
    return pp.gen(u, text), mv, cf


def capture(code, mv, cflags, func, out, region='GFZE01'):
    if mv != 'GC/1.3.2':
        raise SystemExit(f'unit compiles with {mv}; only GC/1.3.2 addresses are known')
    out = pathlib.Path(out).resolve(); out.mkdir(parents=True, exist_ok=True)
    for old in out.glob('*.json'):
        old.unlink()
    cflags = cflags.replace('-DVERSION_GFZE01', f'-DVERSION_{region}').replace('build/GFZE01/include', f'build/{region}/include')
    (out / 'unit.c').write_text(code)
    (out / 'flags.txt').write_text(cflags + '\n')
    script = out / 'capture.gdb'
    script.write_text(f'''set pagination off
set confirm off
set debuginfod enabled off
handle SIGSEGV nostop noprint pass
handle SIGILL nostop noprint pass
handle SIGUSR1 nostop noprint pass
break call_EntryProc
run
delete
python
import sys
sys.path.insert(0, {str(HERE)!r})
end
source {HERE / 'mwcc132_snapshot.py'}
mwcc132-capture {out} {func}
continue
quit
''')
    cmd = ['gdb', '-q', '-batch', '-x', str(script), '--args', str(ROOT / 'build/tools/wibo'),
           str(ROOT / f'build/compilers/{mv}/mwcceppc.exe')] + shlex.split(cflags) + ['-c', str(out / 'unit.c'), '-o', str(out / 'unit.o')]
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT, timeout=900)
    (out / 'gdb.log').write_text(r.stdout + r.stderr)
    if not (out / 'unit.o').exists():
        raise SystemExit(f'compile failed; see {out / "gdb.log"}')
    if not list(out.glob('coloring-*-after.json')):
        raise SystemExit(f'no coloring captured for {func}; see {out / "gdb.log"}')
    return out


def instruction_text(ins):
    regs = []
    for o in ins['operands']:
        if o['kind'] == 0 and o['class'] == 4:
            regs.append(f"v{o['reg']}" if o['reg'] >= 32 else f"r{o['reg']}")
        elif o['kind'] == 0 and o['class'] == 3:
            regs.append(f"f{o['reg']}")
        elif o['kind'] in (1, 2):
            regs.append(str(o['value_signed']))
    return f"{ins['opcode_descriptor']['mnemonic']} {','.join(regs[:4])}"


def simplify_passes(order):
    """Assign each vreg its simplify pass (1-based) from reversed(simplify_order)."""
    passes = {}
    p = 1
    prev = -1
    for v in reversed(order):
        if v < prev:
            p += 1
        passes[v] = p
        prev = v
    return passes


def degree_at_pass1(v, bnodes, passes):
    """Degree of v when Pass 1 of Simplify visits it (after removing Pass-1 neighbors < v)."""
    nb = bnodes[v]['neighbors']
    removed = sum(1 for u in nb if 32 <= u < v and passes.get(u) == 1)
    return len(nb) - removed


def report(out, index=None, reg_class='gpr'):
    out = pathlib.Path(out)
    op_class = 4 if reg_class == 'gpr' else 3
    prefix = 'r' if reg_class == 'gpr' else 'f'
    afters = sorted(out.glob(f'coloring-*-{reg_class}-*-after.json'))
    if index:
        afters = [a for a in afters if a.name.startswith(f'coloring-{index}-')]
    for path in afters:
        idx = path.name.split('-')[1]
        before = json.loads(path.with_name(path.name.replace('-after', '-before')).read_text())
        after = json.loads(path.read_text())
        alloc = json.loads((out / f'allocator-{idx}.json').read_text())
        first_def = {}
        uses = {}
        for b in alloc['blocks']:
            for ins in b['instructions']:
                regs = [o['reg'] for o in ins['operands'] if o['kind'] == 0 and o['class'] == op_class and o['reg'] >= 32]
                for k, v in enumerate(regs):
                    uses[v] = uses.get(v, 0) + 1
                    if k == 0 and v not in first_def:
                        first_def[v] = f"b{b['index']} {instruction_text(ins)}"
        name = (out / f'function-{idx}.txt').read_text().strip() if (out / f'function-{idx}.txt').exists() else '?'
        pos = {v: i for i, v in enumerate(before['simplify_order'])}
        passes = simplify_passes(before['simplify_order'])
        nodes = {n['virtual_register']: n for n in after['nodes']}
        bnodes = {n['virtual_register']: n for n in before['nodes']}
        print(f"== {name} allocation {idx} {path.name}: {after['virtual_register_count']} {reg_class.upper()} vregs, "
              f"coalesce ranges {alloc.get('coalesce_ranges')}")
        print(f"{'vreg':>5} {'color':>5} {'pos':>4} {'pass':>4} {'init':>4} {'p1deg':>5} {'deg':>4} {'uses':>4}  name / first definition")
        for v in before['simplify_order']:
            n = nodes.get(v, bnodes.get(v))
            phys = n['physical_register']
            col = f'{prefix}{phys}' if phys >= 0 else '-'
            p1d = degree_at_pass1(v, bnodes, passes)
            print(f"{v:5d} {col:>5} {pos[v]:4d} {passes[v]:4d} {len(bnodes[v]['neighbors']):4d} {p1d:5d} {bnodes[v]['degree']:4d} "
                  f"{uses.get(v, 0):4d}  {n.get('name') or ''!s:14s} {first_def.get(v, '')}")


def diff_captures(dir_a, dir_b, reg_class='gpr'):
    """Highlight Pass-2+ and callee-saved register differences between two capture dirs."""
    prefix = 'r' if reg_class == 'gpr' else 'f'
    cutoff = 14
    for label, d in [('A', pathlib.Path(dir_a)), ('B', pathlib.Path(dir_b))]:
        afters = sorted(d.glob(f'coloring-*-{reg_class}-*-after.json'))
        if not afters:
            print(f'{label} ({d}): no {reg_class} coloring')
            continue
        p = afters[-1]
        idx = p.name.split('-')[1]
        before = json.loads(p.with_name(p.name.replace('-after', '-before')).read_text())
        after = json.loads(p.read_text())
        alloc = json.loads((d / f'allocator-{idx}.json').read_text())
        op_class = 4 if reg_class == 'gpr' else 3
        first_def = {}
        for b in alloc['blocks']:
            for ins in b['instructions']:
                regs = [o['reg'] for o in ins['operands'] if o['kind'] == 0 and o['class'] == op_class and o['reg'] >= 32]
                if regs and regs[0] not in first_def:
                    first_def[regs[0]] = f"b{b['index']} {instruction_text(ins)}"
        passes = simplify_passes(before['simplify_order'])
        nodes = {n['virtual_register']: n for n in after['nodes']}
        bnodes = {n['virtual_register']: n for n in before['nodes']}
        print(f"== {label}: {d.name} ({after['virtual_register_count']} {reg_class.upper()} vregs) ==")
        for pos, v in enumerate(before['simplify_order']):
            n = nodes.get(v, bnodes.get(v))
            phys = n['physical_register']
            if passes[v] > 1 or phys >= cutoff:
                col = f'{prefix}{phys}' if phys >= 0 else '-'
                p1d = degree_at_pass1(v, bnodes, passes)
                print(f"  pos={pos:2d} pass={passes[v]} v{v:<3d} -> {col:<4s} init={len(bnodes[v]['neighbors']):2d} "
                      f"p1deg={p1d:2d} res={bnodes[v]['degree']:2d}  {n.get('name') or ''!s:14s} {first_def.get(v, '')}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src', nargs='?'); ap.add_argument('func', nargs='?')
    ap.add_argument('--variants', nargs=2, metavar=('VF', 'NAME'))
    ap.add_argument('--out'); ap.add_argument('--region', default='GFZE01')
    ap.add_argument('--report', metavar='DIR'); ap.add_argument('--index')
    ap.add_argument('--class', dest='reg_class', choices=['gpr', 'fpr'], default='gpr')
    ap.add_argument('--diff', nargs=2, metavar=('DIR_A', 'DIR_B'))
    a = ap.parse_args()
    if a.diff:
        return diff_captures(a.diff[0], a.diff[1], a.reg_class)
    if a.report:
        return report(a.report, a.index, a.reg_class)
    code, mv, cf = unit_source(a.src, a.func, *(a.variants or (None, None)))
    out = a.out or str(ROOT / '.fzgx' / 'capture' / (a.func + (f'.{a.variants[1]}' if a.variants else '')))
    report(capture(code, mv, cf, a.func, out, a.region), reg_class=a.reg_class)


if __name__ == '__main__':
    main()
