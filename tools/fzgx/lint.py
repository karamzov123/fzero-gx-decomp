"""Shiftability and style lint for src/**/*.c.

Rules (docs/CODING_RULES.md):
  A1  no integer literal in 0x80000000..0x817FFFFF (cached RAM) or
      0xC0000000..0xC17FFFFF (uncached) or 0xCC000000..0xCC00FFFF (hardware
      registers) outside include/dolphin/hw_regs.h
  A2  no cast of a literal to a pointer:  (T *)0x...
  A3  assembly bodies require reviewed, span-specific original-assembly evidence
  S1  no `goto` without a justification comment on the same or previous line
  S2  no `volatile` / codegen-only `union` without a justification comment
  P1  a TU block (`fzgx:begin`..`fzgx:end`) must reset every optimizer pragma it sets: a leaked
      setting steers every later block once the TU compiles as one unit
      (tools/consolidate/pragma_reset.py --apply FILE fixes it without changing any object)
  H1  a generated data-import header (include/rel/<module>/data/*.h, include/dol/data/*.h) that
      no source or header includes: its data unit was retired, so delete it
  D1  no extern object declared as both an integer (u32/s32/int) and a pointer across src/**/*.c
A line may opt out with `// fzgx-allow: <rule> <reason>`.
"""

from __future__ import annotations

import re
from pathlib import Path
from typing import Iterable, List, Tuple

from .project import ROOT
from . import original_assembly

HEX_RE = re.compile(r"\b0[xX]([0-9A-Fa-f]{8})\b")
PTR_CAST_RE = re.compile(r"\(\s*[\w\s]+\*\s*\)\s*0[xX][0-9A-Fa-f]+")
ALLOW_RE = re.compile(r"fzgx-allow:\s*(\w+(?:,\w+)*)")
RANGES = [(0x80000000, 0x817FFFFF), (0xC0000000, 0xC17FFFFF), (0xCC000000, 0xCC00FFFF)]
EXEMPT = {"include/dolphin/hw_regs.h"}


def _rel(path: Path) -> str:
    try:
        return path.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return path.as_posix()


def allocator_scaffolding(source: str) -> bool:
    """Recognize observed diagnostic tricks, not arbitrary legitimate padding."""
    return any(re.search(r'\blab_pad\s*\[', line.split('//', 1)[0]) or
               'fzgx: keeps the web at its definition' in line
               for line in source.splitlines())


BLOCK_RE = re.compile(r"^/\* fzgx:begin (\w+)[^\n]*\*/[ \t]*$(.*?)^/\* fzgx:end \1 \*/", re.M | re.S)
PRAGMA_RE = re.compile(r"^[ \t]*#pragma[ \t]+(\w+)(?:[ \t]+(\S+))?", re.M)
PRAGMA_STATELESS = {"section", "once", "pack", "options", "mark", "warning"}


def pragma_leaks(text: str) -> List[Tuple[int, str]]:
    """(line, message) for each block that leaves an optimizer pragma set; `push` saves the
    whole state and `pop` restores it."""
    out: List[Tuple[int, str]] = []
    for b in BLOCK_RE.finditer(text):
        stack: dict = {}
        saved: list = []
        for k, v in PRAGMA_RE.findall(b.group(2)):
            if k in PRAGMA_STATELESS:
                continue
            if k == "push":
                saved.append({x: list(y) for x, y in stack.items()})
            elif k == "pop":
                if saved:
                    stack = saved.pop()
            elif v == "reset":
                if stack.get(k):
                    stack[k].pop()
            elif v:
                stack.setdefault(k, []).append(v)
        left = sorted(k for k, vs in stack.items() if vs)
        if left:
            line = text.count("\n", 0, b.end(2)) + 1
            out.append((line, f"block {b.group(1)} leaves #pragma {', '.join(left)} set; add a reset"))
    return out


def lint_file(path: Path) -> List[Tuple[str, int, str]]:
    if _rel(path) in EXEMPT:
        return []
    findings: List[Tuple[str, int, str]] = []
    text = path.read_text(errors="replace")
    lines = text.splitlines()
    if path.suffix == '.c':
        findings.extend(original_assembly.findings(path, text))
        if "fzgx:begin" in text:
            findings.extend(("P1", line, msg) for line, msg in pragma_leaks(text))
    for i, line in enumerate(lines, 1):
        code = line.split("//", 1)[0]
        allow = {r for m in ALLOW_RE.finditer(line) for r in m.group(1).split(",")}  # every allow comment on the line
        prev = lines[i - 2] if i >= 2 else ""
        justified = "//" in line or "//" in prev or "/*" in line or "/*" in prev
        for m in HEX_RE.finditer(code):
            v = int(m.group(1), 16)
            if v == 0x80000000:
                continue  # the sign-bit mask, not an address (nothing is addressed at the RAM base itself)
            if any(lo <= v <= hi for lo, hi in RANGES) and "A1" not in allow:
                findings.append(("A1", i, f"hardcoded address 0x{v:08X}; use a symbol"))
        if PTR_CAST_RE.search(code) and "A2" not in allow:
            findings.append(("A2", i, "literal cast to pointer; declare an extern symbol"))
        # Preserve the existing direct-header check; scoped source approvals do
        # not create an implicit exemption for every .h file.
        if path.suffix != '.c' and re.search(r'\b(?:asm|__asm__)\s*(?:volatile\s*)?\{', code):
            findings.append(("A3", i, "inline assembly body outside reviewed C-source spans"))
        if re.search(r"\bgoto\b", code) and not justified and "S1" not in allow:
            findings.append(("S1", i, "goto without a justification comment"))
        if re.search(r"\bvolatile\b", code) and not justified and "S2" not in allow:
            findings.append(("S2", i, "volatile without a justification comment"))
    return findings


DATA_HEADER_GLOBS = ("include/rel/*/data/*.h", "include/dol/data/*.h")
INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)


def orphan_data_headers() -> List[Tuple[str, str, int, str]]:
    """H1 findings: generated data headers nothing includes any more."""
    headers = {h.relative_to(ROOT / "include").as_posix(): h
               for g in DATA_HEADER_GLOBS for h in ROOT.glob(g)}
    if not headers:
        return []
    included = set()
    for top in ("src", "include"):
        for f in (ROOT / top).rglob("*"):
            if f.suffix in (".c", ".h", ".inc", ".cpp"):
                included.update(INCLUDE_RE.findall(f.read_text(errors="replace")))
    return [(_rel(path), "H1", 1, "data header nothing includes; delete it with its retired data unit")
            for name, path in sorted(headers.items()) if name not in included]


EXTERN_OBJ_RE = re.compile(
    r'^\s*extern\s+([^;(){}=]*?(?:\(\s*\*\s*)?)\b((?:lbl|fn)_[0-9A-Fa-f_]+|[A-Za-z_]\w*)\b(\s*\))?\s*((?:\[[^\]]*\])*)\s*;',
    re.M,
)
INT_SCALAR_RE = re.compile(r'^(?:u32|s32|int)\s*X$')


def int_ptr_decl_mismatches() -> List[Tuple[str, str, int, str]]:
    """D1 findings: extern objects declared as both an integer scalar and a pointer across src/."""
    by: dict[str, dict[str, list[Tuple[Path, int]]]] = {}
    for p in sorted((ROOT / "src").rglob("*.c")):
        text = p.read_text(errors="replace")
        for m in EXTERN_OBJ_RE.finditer(text):
            pre, name, close, arr = m.groups()
            if not name.startswith("lbl_") and not re.match(r'[a-z]', name):
                continue
            line = text.count("\n", 0, m.start()) + 1
            raw_line = text.splitlines()[line - 1]
            if "D1" in {r for am in ALLOW_RE.finditer(raw_line) for r in am.group(1).split(",")}:
                continue
            ty = re.sub(r'\s+', ' ', f"{pre}X{close or ''}{arr}").strip()
            ty = re.sub(r'\bextern\b|\bstatic\b', '', ty).strip()
            by.setdefault(name, {}).setdefault(ty, []).append((p, line))
    out: List[Tuple[str, str, int, str]] = []
    for sym, types in sorted(by.items()):
        ints = [t for t in types if INT_SCALAR_RE.match(t)]
        ptrs = [t for t in types if "*" in t]
        if ints and ptrs:
            for t in ints:
                for p, line in types[t]:
                    out.append((
                        _rel(p), "D1", line,
                        f"{sym} declared as {t.replace(' X', '')} here but as pointer ({', '.join(ptrs)}) elsewhere",
                    ))
    return out


def lint_paths(paths: Iterable[Path]) -> List[Tuple[str, str, int, str]]:
    out: List[Tuple[str, str, int, str]] = []
    for p in paths:
        files = [p] if p.is_file() else sorted(p.rglob("*.c")) + sorted(p.rglob("*.h"))
        for f in files:
            for rule, line, msg in lint_file(f):
                out.append((_rel(f), rule, line, msg))
    return out
