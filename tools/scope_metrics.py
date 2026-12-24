#!/usr/bin/env python3
"""Measure the recompilation-scope requirements (docs/RECOMPILATION_SCOPE.md, R1-R7), USA GFZE01.

  python3 tools/scope_metrics.py [--rev REV] [--json] [--list]

Reads the working tree, or any git revision with --rev (nothing is checked out), so two points in
history are measured with the same definitions. Each measure is a plain count over committed
files; the definitions are the patterns below, not hand counts.
"""
import argparse, collections, json, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fzgx.project import resolve_units

VERSION = 'GFZE01'
INTRINSICS = ('cntlzw rlwinm rlwimi rlwnm fabs fnabs frsqrte fres fsel sync isync eieio lhbrx lwbrx '
              'sthbrx stwbrx dcbf dcbst dcbt dcbz dcbi icbi mfspr mtspr setflm mulhw mulhwu abs labs').split()
PRAGMA_SETTINGS = (r'(?:opt_\w+|optimization_level|scheduling|peephole|global_optimizer|optimize_for_size|fp_contract|'
                   r'inline_depth|inline_max_size|inline_bottom_up|auto_inline|always_inline|dont_inline|'
                   r'defer_codegen|use_lmw_stmw|readonly_strings)')
# a pragma counts as noted when the comment right above it carries a device marker, a CRI marker or a
# decision/evidence reference (DECISIONS.md entry, owner ruling, SDK source evidence)
PRAGMA_NOTE = re.compile(r'WARNING: compiler-diff device|COMPILER STAND-IN|DECISIONS\.md|\bowner\b|'
                         r'\bC\d{2}\b|SDK source has|PRAGMA EVIDENCE:|STRIPPED-FUNCTION STAND-IN')
# configure.py: the DOL library is GC/1.2.5n with cflags_base; module_defaults() reads the REL compilers.
DOL_DEFAULT_VERSION = 'GC/1.2.5n'
# directories scanned for the marker and pragma counts (a header can carry them too)
MARKER_KEYS = ('devices', 'stand_ins', 'lost_code', 'cri_behaviour', 'pragma_setters')
PATTERNS = {
    'hw_literals': re.compile(r'\b0x(?:CC|cc|E0|e0)00[0-9A-Fa-f]{4}\b'),
    'intrinsics': re.compile(r'\b__(?:' + '|'.join(INTRINSICS) + r')\s*\('),
    'addr_to_int': re.compile(r'\(\s*(?:u32|s32|int|unsigned int|unsigned long|long)\s*\)\s*&'),
    'unk_views': re.compile(r'\*\s*\(\s*[A-Za-z_]\w*\s*\*+\s*\)\s*&[^;]*?\bunk_'),
    'devices': re.compile(r'WARNING: compiler-diff device'),
    'lost_code': re.compile(r'STRIPPED-FUNCTION STAND-IN'),  # docs/LOST_CODE.md: not devices (owner, 2026-12-17)
    'stand_ins': re.compile(r'COMPILER STAND-IN'),  # steering, original form unknown
    'cri_behaviour': re.compile(r'suspected CRI compiler difference'),  # subset of devices (owner, 2026-12-24)
    # every pragma that sets a code-generation or layout option (`reset` restores one and is not counted)
    'pragma_setters': re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+' + PRAGMA_SETTINGS
                                 + r'[ \t]*(?:\([ \t]*\w+[ \t]*\)|[ \t](?:on|off|\d+)\b)', re.M),
    'scaffolding': re.compile(r'\b(?:fzgx_obj_\w+|\w+__fzgx_offset_\w+)'),
    'primer': re.compile(r'\.fzgxpool'),
    'noprologue': re.compile(r'/\* fzgx:begin \S+ noprologue'),
    # R5 review queues (REL game code), wider than unk_views/addr_to_int: a dereference of a cast at a
    # constant offset (`*(u32 *)(p + 0x38)`, `*(f32 *)((u8 *)obj + 8)`) is a byte-offset view of a layout
    # that is not typed yet; a cast of an address or a pointer-typed expression to an integer type
    # holds a pointer in an integer. Both break a port to another pointer size or byte order. Some
    # sites are legitimate (byte buffers, file formats); these are queues, not certified defects.
    'offset_views': re.compile(r'\*\s*\(\s*(?:const\s+|volatile\s+)*[A-Za-z_]\w*\s*\*+\s*\)\s*'
                               r'\([^;]{0,120}?[+-]\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\)'),
    'ptr_to_int': re.compile(r'\(\s*(?:u32|s32|int)\s*\)\s*(?:\(\s*void\s*\*\s*\)|&|lbl_\w+\s*[.\-])'),
}


class Tree:
    def __init__(self, rev):
        self.rev = rev

    def files(self, prefix):
        if self.rev:
            out = subprocess.run(['git', 'ls-tree', '-r', '--name-only', self.rev, '--', prefix],
                                 capture_output=True, text=True, check=True).stdout
        else:
            out = subprocess.run(['git', 'ls-files', '--', prefix], capture_output=True, text=True, check=True).stdout
            out += subprocess.run(['git', 'ls-files', '--others', '--exclude-standard', '--', prefix],
                                  capture_output=True, text=True).stdout
        return [l for l in out.splitlines() if l]

    def read(self, path):
        if self.rev:
            r = subprocess.run(['git', 'show', f'{self.rev}:{path}'], capture_output=True)
            return r.stdout.decode('utf-8', 'replace') if r.returncode == 0 else None
        try:
            return open(path, encoding='utf-8', errors='replace').read()
        except OSError:
            return None


def measure(tree):
    units = json.loads(tree.read(f'config/{VERSION}/units.json'))
    # revisions before the library table state every unit's settings in units.json
    if 'LIBRARIES' in (tree.read('tools/fzgx/project.py') or ''):
        resolve_units(units)
    usa = [u for u in units if u.get('status') == 'matching' and VERSION in u.get('matching_for', [VERSION])]
    code = [u for u in usa if not u.get('data')]
    m = collections.OrderedDict()
    m['code_units'] = len(code)
    m['code_units_by_module'] = dict(collections.Counter(u['module'] for u in code).most_common())
    m['asm_units'] = sum(1 for u in code if u.get('asm'))
    m['data_units'] = sum(1 for u in usa if u.get('data'))
    m['pool_remapped_units'] = sum(1 for u in code if u.get('pool'))
    # R1: active REL source containers, not proof of retail TU boundaries.
    # Tagged units share a container; direct units no longer carry a tu key.
    per_tu = collections.Counter((u['module'], u.get('tu') or u['source'])
                                 for u in code if u['module'] != 'main')
    m['rel_tu_files'] = len(per_tu)
    m['rel_tu_files_one_unit'] = sum(1 for n in per_tu.values() if n == 1)
    m['rel_tu_files_multi_unit'] = sum(1 for n in per_tu.values() if n > 1)
    # TU maps: mapped functions per executable
    mapped = 0
    for p in tree.files(f'config/{VERSION}'):
        if p.endswith('/tus.json'):
            d = json.loads(tree.read(p)); mapped += sum(len(t['functions']) for t in d['tus'])
    dol = tree.read(f'state/tumap/{VERSION}_main.json')
    m['rel_tus_json'] = sum(1 for p in tree.files(f'config/{VERSION}') if p.endswith('/tus.json'))
    m['rel_mapped_functions'] = mapped
    if dol:
        d = json.loads(dol)
        m['dol_map_tus'] = len(d['tus'])
        m['dol_mapped_functions'] = sum(len(t['functions']) for t in d['tus'])
        tu_of = {f: t['file'] for t in d['tus'] for f in t['functions']}
        dol_units = collections.Counter()
        for u in code:
            if u['module'] == 'main':
                for t in {tu_of.get(s) for s in u['symbols']} - {None}:
                    dol_units[t] += 1
        m['dol_tus_one_unit'] = sum(1 for n in dol_units.values() if n == 1)
        m['dol_tus_with_units'] = len(dol_units)
    # source-pattern counts
    counts = collections.Counter(); files = collections.Counter(); unnoted = []
    for path in tree.files('src') + tree.files('include'):
        if not path.endswith(('.c', '.h', '.cpp')):
            continue
        text = tree.read(path) or ''
        rel = path.startswith('src/rel/')
        for k, pat in PATTERNS.items():
            if k in ('hw_literals', 'intrinsics', 'addr_to_int', 'unk_views', 'offset_views', 'ptr_to_int') and not rel:
                continue
            if k == 'scaffolding' or (path.startswith('include/') and k not in MARKER_KEYS):
                continue
            n = len(pat.findall(text))
            counts[k] += n; files[k] += bool(n)
        for mo in PATTERNS['pragma_setters'].finditer(text):
            if not PRAGMA_NOTE.search(comment_above(text, mo.start())):
                unnoted.append(f'{path}:{text.count(chr(10), 0, mo.start()) + 1}: {mo.group(0).strip()}')
    names = set()
    for path in tree.files('src'):
        if path.endswith('.c'):
            names |= set(PATTERNS['scaffolding'].findall(tree.read(path) or ''))
    m.update({k: counts[k] for k in PATTERNS if k != 'scaffolding'})
    m['pragma_setters_unnoted'] = len(unnoted)
    overrides = build_overrides(usa, module_defaults(tree))
    m['build_overrides'] = len(overrides)
    m['build_overrides_compiler'] = sum(1 for _, _, v, _ in overrides if v)
    m['build_overrides_flags'] = sum(1 for _, _, _, f in overrides if f)
    m['primer_files'] = files['primer']
    m['scaffolding_names'] = len(names)
    syms = [s for u in code for s in u['symbols']]
    m['functions_in_units'] = len(syms)
    m['fn_named'] = sum(1 for s in syms if re.match(r'fn_[0-9A-Fa-f_]+$', s))
    return m, unnoted, overrides


def comment_above(text, pos):
    """The comment block that ends on the lines right above `pos` (blank lines skipped), or ''."""
    lines = text[:pos].split('\n')[:-1]
    while lines and not lines[-1].strip():
        lines.pop()
    if not lines:
        return ''
    if lines[-1].lstrip().startswith('//'):
        out = []
        while lines and lines[-1].lstrip().startswith('//'):
            out.append(lines.pop())
        return '\n'.join(out)
    if not lines[-1].rstrip().endswith('*/'):
        return ''
    out = []
    while lines:
        out.append(lines.pop())
        if '/*' in out[-1]:
            break
    return '\n'.join(out)


def module_defaults(tree):
    """Default compiler per module at this revision, from configure.py: REL_COMPILERS and GAME_REL_COMPILER,
    or GC/1.3.2 for every REL before those existed. The key None holds the default of the other RELs."""
    text = tree.read('configure.py') or ''
    game = re.search(r"^GAME_REL_COMPILER = [\"']([^\"']+)", text, re.M)
    rels = re.search(r'^REL_COMPILERS = \{(.*?)\}', text, re.M | re.S)
    out = dict(re.findall(r"[\"'](\w+)[\"']\s*:\s*[\"'](GC/[^\"']+)", rels.group(1))) if rels else {}
    out[None] = game.group(1) if game else 'GC/1.3.2'
    out['main'] = DOL_DEFAULT_VERSION
    return out


def build_overrides(units, defaults):
    """Non-asm units whose compiler or GFZE01 flags differ from their module's configure.py default:
    (module, source, mw_version or None when it is the default, extra flags)."""
    out = []
    for u in units:
        if u.get('asm'):
            continue
        default = defaults.get(u['module'], defaults[None])
        version = u.get('mw_version') if u.get('mw_version') not in (None, default) else None
        flags = list(u.get('extra_cflags_for', {}).get(VERSION, u.get('extra_cflags')) or [])
        if version or flags:
            out.append((u['module'], u.get('tu') or u['source'], version, flags))
    return sorted(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--rev'); ap.add_argument('--json', action='store_true')
    ap.add_argument('--list', action='store_true',
                    help='also list the unnoted setting pragmas and the per-unit build overrides')
    a = ap.parse_args()
    m, unnoted, overrides = measure(Tree(a.rev))
    if a.json:
        print(json.dumps(m, indent=1))
    else:
        for k, v in m.items():
            print(f'{k:24s} {v}')
    if a.list:
        print('\nsetting pragmas without a WARNING marker or decision note:')
        for line in unnoted:
            print(f'  {line}')
        print('\nper-unit build overrides (module default from configure.py):')
        for module, src, version, flags in overrides:
            print(f'  {module:14s} {src:48s} {version or "-":10s} {" ".join(flags)}')


if __name__ == '__main__':
    sys.exit(main())
