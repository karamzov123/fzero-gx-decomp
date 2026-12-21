#!/usr/bin/env python3
"""Helper for R7 function-naming batches.

Modes:
  --queue [--min N] [--max M] [--limit K]
      List .c files with remaining unnamed fn_<mod>_<hex> function definitions
      (excludes externs, prototypes, comments, and original_assembly.json).
  --apply MAP.json
      Apply a JSON {old_name: new_name} rename map across src/, include/, and
      config/ after refusing original_assembly.json symbols and checking for
      non-comment identifier collisions.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ORIG_ASM = ROOT / "config" / "original_assembly.json"

COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
FN_DEF_RE = re.compile(
    r"^[ \t]*(?!extern\b|typedef\b|return\b|if\b|while\b|for\b|switch\b)"
    r"[a-zA-Z_][a-zA-Z0-9_\s\*]*\b(fn_[0-9]+_[0-9A-Fa-f]+)\s*\([^;]*?\)\s*\{",
    re.M | re.S,
)


def load_approved_asm_symbols() -> set[str]:
    if not ORIG_ASM.exists():
        return set()
    data = json.loads(ORIG_ASM.read_text(encoding="utf-8"))
    names: set[str] = set()
    for key in ("functions", "entries", "items"):
        val = data.get(key)
        if isinstance(val, dict):
            names.update(val.keys())
        elif isinstance(val, list):
            for item in val:
                if isinstance(item, dict) and "name" in item:
                    names.add(str(item["name"]))
                elif isinstance(item, dict) and "symbol" in item:
                    names.add(str(item["symbol"]))
    if not names and isinstance(data, dict):
        for k, v in data.items():
            if isinstance(v, dict) and ("hash" in v or "sha256" in v or "body_hash" in v):
                names.add(k)
    return names


def strip_comments(text: str) -> str:
    return COMMENT_RE.sub(lambda m: "\n" * m.group(0).count("\n"), text)


def cmd_queue(args: argparse.Namespace) -> int:
    asm_syms = load_approved_asm_symbols()
    rows: list[tuple[int, str]] = []
    for path in sorted((ROOT / "src").rglob("*.c")):
        text = strip_comments(path.read_text(encoding="utf-8", errors="ignore"))
        defs = [m.group(1) for m in FN_DEF_RE.finditer(text) if m.group(1) not in asm_syms]
        if args.min <= len(defs) <= args.max:
            rows.append((len(defs), str(path.relative_to(ROOT))))
    rows.sort()
    for count, rel in rows[: args.limit]:
        print(f"{count:4d}  {rel}")
    return 0


def iter_target_files() -> list[Path]:
    out: list[Path] = []
    for top in ("src", "include", "config"):
        base = ROOT / top
        if not base.exists():
            continue
        for dirpath, _, filenames in os.walk(base):
            for fn in filenames:
                if fn.endswith((".c", ".h", ".txt", ".json")):
                    out.append(Path(dirpath) / fn)
    return out


def cmd_apply(args: argparse.Namespace) -> int:
    renames: dict[str, str] = json.loads(Path(args.apply).read_text(encoding="utf-8"))
    if not renames:
        print("Empty rename map; nothing to do.")
        return 0

    asm_syms = load_approved_asm_symbols()
    blocked = sorted(k for k in renames if k in asm_syms)
    if blocked:
        print("ERROR: refusing to rename original_assembly.json symbols:", file=sys.stderr)
        for name in blocked:
            print(f"  - {name}", file=sys.stderr)
        return 1

    targets = iter_target_files()
    collisions: list[tuple[str, str]] = []
    new_names = list(renames.values())
    new_pat = re.compile(r"\b(" + "|".join(re.escape(n) for n in new_names) + r")\b")
    for path in targets:
        if path.suffix in (".c", ".h"):
            raw = path.read_text(encoding="utf-8", errors="ignore")
            code = strip_comments(raw)
            for m in new_pat.finditer(code):
                collisions.append((m.group(1), str(path.relative_to(ROOT))))
    if collisions:
        print("ERROR: non-comment collisions found:", file=sys.stderr)
        for name, rel in sorted(set(collisions))[:20]:
            print(f"  - {name} in {rel}", file=sys.stderr)
        return 1

    pattern = re.compile(r"\b(" + "|".join(re.escape(k) for k in renames) + r")\b")
    changed = 0
    for path in targets:
        text = path.read_text(encoding="utf-8", errors="ignore")
        new_text = pattern.sub(lambda m: renames[m.group(1)], text)
        if new_text != text:
            path.write_text(new_text, encoding="utf-8")
            changed += 1
    print(f"Applied {len(renames)} rename(s) across {changed} file(s).")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="R7 function-naming helper")
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--queue", action="store_true", help="List files with remaining fn_ definitions")
    group.add_argument("--apply", metavar="MAP.json", help="Apply a JSON rename map safely")
    parser.add_argument("--min", type=int, default=1, help="Minimum fn_ count for --queue")
    parser.add_argument("--max", type=int, default=20, help="Maximum fn_ count for --queue")
    parser.add_argument("--limit", type=int, default=20, help="Max rows for --queue")
    args = parser.parse_args()
    if args.queue:
        return cmd_queue(args)
    return cmd_apply(args)


if __name__ == "__main__":
    raise SystemExit(main())
