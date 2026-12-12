"""Recompilation-scope counters (docs/RECOMPILATION_SCOPE.md), per module.

`fzgx scope` is the source for every count quoted in docs, commit messages and PR text:
run it before and after a batch and quote the difference. It reads only units.json and src/,
so it needs no build.

  units      generated build units (code units, `asm: true` units, `data: true` units)
  pool       units carrying a `pool` literal-remap map (R3)
  primers    `.fzgxpool` section declarations in src/ (layout primers, R2/R3)
  noprologue TU blocks marked `noprologue` (R1)
  devices    `WARNING: compiler-diff device` markers (R6)
"""

from __future__ import annotations

import json
import re
from collections import Counter, defaultdict
from pathlib import Path

from .project import ROOT

UNITS = ROOT / "config/GFZE01/units.json"
SRC = ROOT / "src"
COLUMNS = ("code", "asm", "data", "pool", "primers", "noprologue", "devices")
PRIMER_RE = re.compile(r'__declspec\(section "\.fzgxpool"\)')
NOPROLOGUE_RE = re.compile(r"^/\* fzgx:begin \w+ [^*]*\bnoprologue\b", re.M)
DEVICE_RE = re.compile(r"WARNING: compiler-diff device")


def module_of(rel: str) -> str:
    """Module of a source path relative to src/ (`dol/...` is the DOL, `main`)."""
    parts = rel.split("/")
    return parts[1] if parts[0] == "rel" and len(parts) > 2 else "main"


def measure(module: str | None = None) -> dict:
    rows: dict = defaultdict(Counter)
    data_units: dict = defaultdict(list)
    for u in json.loads(UNITS.read_text()):
        m = u["module"]
        kind = "data" if u.get("data") else "asm" if u.get("asm") else "code"
        rows[m][kind] += 1
        if u.get("pool"):
            rows[m]["pool"] += 1
        if kind == "data":
            data_units[m].append(u["source"])
    for path in sorted(SRC.rglob("*.c")):
        text = path.read_text(errors="replace")
        m = module_of(path.relative_to(SRC).as_posix())
        rows[m]["primers"] += len(PRIMER_RE.findall(text))
        rows[m]["noprologue"] += len(NOPROLOGUE_RE.findall(text))
        rows[m]["devices"] += len(DEVICE_RE.findall(text))
    mods = sorted(rows) if module is None else [module]
    return {
        "modules": {m: {c: rows[m][c] for c in COLUMNS} for m in mods},
        "total": {c: sum(rows[m][c] for m in mods) for c in COLUMNS},
        "data_units": {m: sorted(data_units[m]) for m in mods if data_units[m]},
    }


def summary(report: dict, list_data: bool = False) -> str:
    width = max([len("module"), len("total")] + [len(m) for m in report["modules"]])
    head = "module".ljust(width) + "".join(c.rjust(11) for c in COLUMNS)
    lines = [head]
    for m, row in report["modules"].items():
        lines.append(m.ljust(width) + "".join(str(row[c]).rjust(11) for c in COLUMNS))
    lines.append("total".ljust(width) + "".join(str(report["total"][c]).rjust(11) for c in COLUMNS))
    if list_data:
        for m, srcs in report["data_units"].items():
            lines.append(f"\n{m} data units ({len(srcs)}):")
            lines.extend(f"  src/{s}" for s in srcs)
    return "\n".join(lines)
