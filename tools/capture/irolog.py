"""MWCC IR optimizer log for one function, from the CC0 recovered compiler source (doldecomp/mweppc).

  uv run python tools/capture/irolog.py SRC FUNC [--body FILE] [--version GC_2_6] [--out DIR]

Shipped compilers have the IR dumper compiled out (`#pragma dumpir` does nothing). mweppc's source
keeps it behind `IRO_Log`; this tool builds mweppc's native Linux compiler with two small patches
(env MWCC_IROLOG=1 turns the log on, MWCC_IROGRAPH=1 dumps the flowgraph after every phase) and
compiles SRC with the unit's exact build.ninja flags. With --body, FILE replaces SRC's text (a
variant to inspect, e.g. with a device pragma removed).

mweppc models GC 2.0 to 2.7 only. The log is evidence for the unit's compiler only when the
dump compiler produces the same bytes for FUNC, so the tool checks two things and reports them:
the native build against the shipped compiler of the same version (whole .text), and FUNC's bytes
against the unit's own compiler (e.g. GC/1.3.2). Do not read a log whose FUNC check failed.

Output under DIR (default .fzgx/irolog/FUNC/): full.log (the whole log), FUNC.log (FUNC's part),
FUNC.events (the decisions without the flowgraphs: propagations, dead assignments, lifetime splits,
loops, CSE) and FUNC.phases (only the phase dumps that changed the flowgraph).

Needs: clang, ld.lld (Linux x86-64), uv, ninja. mweppc is fetched once into .fzgx/mweppc (CC0,
pinned below) and built there; it is a tool, never committed.
"""
import argparse, io, json, os, pathlib, re, shlex, struct, subprocess, sys, tarfile, tempfile, urllib.request

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools' / 'consolidate')); sys.path.insert(0, str(ROOT / 'tools'))
MWEPPC_SHA = '919828d97d33d236da675824d43c5d57332afe74'  # doldecomp/mweppc main, 2026-11-03, CC0
MWEPPC_DIR = ROOT / '.fzgx' / 'mweppc'
PATCHES = [
    ('src/compiler/optimizer/IrOptimizer.c',
     '        IRO_Log = FALSE;\n        IRO_SetupDump();',
     '        { extern char *getenv(const char *); IRO_Log = getenv("MWCC_IROLOG") != 0; }\n        IRO_SetupDump();'),
    ('src/compiler/optimizer/IroDump.c',
     'void IRO_DumpAfterPhase(char* str, Boolean dumpGraph) {\n    if (dumpGraph) {',
     'void IRO_DumpAfterPhase(char* str, Boolean dumpGraph) {\n'
     '    { extern char *getenv(const char *); if (getenv("MWCC_IROGRAPH")) dumpGraph = 1; }\n    if (dumpGraph) {'),
    ('src/compiler/backend/Scheduler.c',
     'void scheduleinstructions(Boolean includePrologEpilog) {\n',
     'extern char *getenv(const char *);\n'
     'static void dump_pcode(const char *title) {\n'
     '    PCodeBlock *b; PCode *i; int n; FILE *f;\n'
     '    if (!getenv("MWCC_PCODE") || !(f = fopen(getenv("MWCC_PCODE"), "a"))) return;\n'
     '    fprintf(f, "==== %s\\n", title);\n'
     '    for (b = pcbasicblocks; b; b = b->nextBlock) {\n'
     '        fprintf(f, "B%d flags=%x\\n", (int)b->blockIndex, (int)b->flags);\n'
     '        for (i = b->firstPCode; i; i = i->nextPCode) {\n'
     '            fprintf(f, "    %-8s", opcodeinfo[i->op].name);\n'
     '            for (n = 0; n < i->argCount; n++) {\n'
     '                PCodeArg *a = &i->args[n];\n'
     '                if (a->kind == PCOp_REGISTER) fprintf(f, " %c%d%s", a->arg == RegClass_GPR ? \'r\' : a->arg == RegClass_FPR ? \'f\' : \'c\', a->data.reg.reg, (a->data.reg.effect & 2) ? "=" : "");\n'
     '                else if (a->kind == PCOp_IMMEDIATE) fprintf(f, " %d", (int)a->data.imm.value);\n'
     '                else if (a->kind == PCOp_MEMORY) fprintf(f, " [%d]", (int)a->data.mem.offset);\n'
     '            }\n'
     '            fprintf(f, "\\n");\n'
     '        }\n    }\n    fclose(f);\n}\n\n'
     'static void schedule_all(Boolean includePrologEpilog);\n'
     'void scheduleinstructions(Boolean includePrologEpilog) {\n'
     '    dump_pcode(includePrologEpilog ? "before final scheduling" : "before scheduling");\n'
     '    schedule_all(includePrologEpilog);\n'
     '    dump_pcode(includePrologEpilog ? "after final scheduling" : "after scheduling");\n}\n\n'
     'static void schedule_all(Boolean includePrologEpilog) {\n'),
    ('src/compiler/backend/Scheduler.c',
     '#include "compiler/Registers.h"\n\n#pragma pack(2)',
     '#include "compiler/Registers.h"\n#include <stdio.h>\n\n#pragma pack(2)'),
]


def fetch_mweppc():
    if (MWEPPC_DIR / 'configure.py').exists():
        return
    url = f'https://codeload.github.com/doldecomp/mweppc/tar.gz/{MWEPPC_SHA}'
    print(f'fetching {url}', file=sys.stderr)
    data = urllib.request.urlopen(url).read()
    MWEPPC_DIR.mkdir(parents=True, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(data)) as tf:
        for m in tf.getmembers():
            parts = pathlib.PurePosixPath(m.name).parts[1:]
            if not parts or '..' in parts or m.issym() or m.islnk():
                continue
            m.name = str(pathlib.PurePosixPath(*parts))
            tf.extract(m, MWEPPC_DIR)


def build(version):
    fetch_mweppc()
    for rel, old, new in PATCHES:
        p = MWEPPC_DIR / rel
        t = p.read_text()
        if new in t:
            continue
        if t.count(old) != 1:
            raise SystemExit(f'{rel}: patch anchor not found once')
        p.write_text(t.replace(old, new))
    exe = MWEPPC_DIR / 'build' / version / 'native' / 'mwcceppc'
    env = {k: v for k, v in os.environ.items() if k != 'VIRTUAL_ENV'}
    run = lambda cmd: subprocess.run(cmd, cwd=MWEPPC_DIR, check=True, stdout=subprocess.DEVNULL, env=env)
    if not (MWEPPC_DIR / '.venv').exists():
        run(['uv', 'sync'])
    run(['uv', 'run', 'python', 'configure.py', '--version', version])
    run(['ninja', f'build/{version}/native/mwcceppc'])
    return exe


def functions(obj):
    """{name: bytes} of the sized STT_FUNC symbols of a big-endian ELF32 object."""
    shoff, = struct.unpack_from('>I', obj, 0x20)
    shentsize, shnum = struct.unpack_from('>HH', obj, 0x2E)
    secs = [struct.unpack_from('>IIIIIIIIII', obj, shoff + i * shentsize) for i in range(shnum)]
    out = {}
    for s in secs:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        strtab = secs[s[6]]
        for off in range(s[4], s[4] + s[5], 16):
            name, value, size, info, _, shndx = struct.unpack_from('>IIIBBH', obj, off)
            if info & 0xF != 2 or not size or shndx >= len(secs):
                continue
            n = obj[strtab[4] + name:obj.index(b'\0', strtab[4] + name)].decode()
            base = secs[shndx][4]
            out[n] = obj[base + value:base + value + size]
    return out


def compile_with(cmd, text, cflags, td, env=None):
    src = pathlib.Path(td) / 'u.c'; obj = pathlib.Path(td) / 'u.o'
    src.write_text(text)
    if obj.exists():
        obj.unlink()
    r = subprocess.run(cmd + shlex.split(cflags) + ['-c', str(src), '-o', str(obj)],
                       capture_output=True, text=True, cwd=ROOT, env=env)
    if r.returncode or not obj.exists():
        raise SystemExit(f'compile failed ({cmd[-1]}):\n{r.stdout}{r.stderr}')
    return obj.read_bytes()


def split_log(log, func):
    parts = re.split(r'(?m)^(?=Starting function )', log)
    mine = next((p for p in parts if p.startswith(f'Starting function {func}\n')), None)
    if mine is None:
        raise SystemExit(f'{func} not in the log')
    graph_line = re.compile(r'^(\s*\d+: |Flowgraph node|Succ =|Pred =|MustReach|LoopDepth|Dom:|\s*$|-{20,})')
    events = [l for l in mine.splitlines() if not graph_line.match(l) and not l.startswith('Dumping function')]
    def shape(chunk):
        # Linear indices are renumbered between passes: compare operators and operands, not numbers.
        out = []
        for l in chunk.splitlines():
            m = re.match(r'^\s*\d+: (.*)', l)
            if m:
                ir = m.group(1)
                out.append(ir if ir.startswith('Operand ') else re.sub(r'\d+', '#', ir))
        return out

    phases, last = [], None
    for chunk in re.split(r'(?m)^(?=Dumping function )', mine)[1:]:
        body = shape(chunk)
        if body != last:
            phases.append(chunk)
            last = body
    return mine, '\n'.join(events) + '\n', ''.join(phases)


def main(argv=None):
    ap = argparse.ArgumentParser(description=(__doc__ or '').split('\n\n')[0])
    ap.add_argument('src'); ap.add_argument('func')
    ap.add_argument('--body', help='compile this file instead of SRC (same unit flags)')
    ap.add_argument('--version', default='GC_2_6', help='mweppc version to build (GC_2_0 .. GC_2_7)')
    ap.add_argument('--out')
    a = ap.parse_args(argv)
    import devprobe as d
    units = d.ninja_units()
    key = a.src if a.src.startswith(('src/', 'build/')) else f'src/{a.src}'
    if key not in units:
        raise SystemExit(f'{key}: no compile rule in build.ninja (give the TU file or its build/GFZE01/gen unit)')
    unit_mv, cflags = units[key]
    text = pathlib.Path(a.body or key).read_text()
    exe = build(a.version)
    shipped = f'GC/{a.version[3:].replace("_", ".")}'
    wibo = [str(ROOT / 'build/tools/wibo')]
    out = pathlib.Path(a.out or ROOT / '.fzgx' / 'irolog' / a.func)
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as td:
        env = dict(os.environ, MWCC_IROLOG='1', MWCC_IROGRAPH='1')
        native = compile_with([str(exe)], text, cflags, td, env)
        log = (pathlib.Path(td) / 'u.log').read_text(errors='replace')
        ref = compile_with(wibo + [str(ROOT / f'build/compilers/{shipped}/mwcceppc.exe')], text, cflags, td)
        own = compile_with(wibo + [str(ROOT / f'build/compilers/{unit_mv}/mwcceppc.exe')], text, cflags, td)
    fn, fr, fo = functions(native), functions(ref), functions(own)
    same_build = fn == fr
    same_unit = a.func in fn and fn.get(a.func) == fo.get(a.func)
    (out / 'full.log').write_text(log)
    mine, events, phases = split_log(log, a.func)
    (out / f'{a.func}.log').write_text(mine)
    (out / f'{a.func}.events').write_text(events)
    (out / f'{a.func}.phases').write_text(phases)
    print(json.dumps({'out': str(out), 'dump_compiler': f'mweppc {a.version} native',
                      'native_equals_shipped': same_build, 'unit_compiler': unit_mv,
                      'func_equals_unit_compiler': same_unit,
                      'events': events.count('\n')}, indent=1))
    if not (same_build and same_unit):
        print('WARNING: the dump compiler does not reproduce the unit for this function; the log is not evidence',
              file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
