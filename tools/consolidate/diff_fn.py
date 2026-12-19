"""One-shot function diff and mismatch reporter wrapping build/tools/objdiff-cli and report.json.

  diff_fn.py [--version VER]
      List every function with fuzzy_match_percent < 100 in build/<VER>/report.json.

  diff_fn.py UNIT SYM [--limit N]
      Run objdiff-cli in one-shot JSON mode for UNIT / SYM and print only differing
      instructions (default --limit 40).
"""
import argparse
import json
import pathlib
import subprocess
import sys


def list_mismatches(version: str) -> int:
    report_path = pathlib.Path("build") / version / "report.json"
    if not report_path.exists():
        print(f"error: {report_path} not found", file=sys.stderr)
        return 1
    data = json.loads(report_path.read_text())
    found = 0
    for unit in data.get("units", []):
        for fn in unit.get("functions", []):
            pct = fn.get("fuzzy_match_percent", 100.0)
            if pct < 100.0:
                print(f"{unit['name']}  {fn['name']}  {pct:.5f}%")
                found += 1
    if found == 0:
        print(f"{version}: 0 mismatched functions")
    return 0


def diff_symbol(unit: str, sym: str, limit: int) -> int:
    objdiff = pathlib.Path("build/tools/objdiff-cli")
    if not objdiff.exists():
        print(f"error: {objdiff} not found", file=sys.stderr)
        return 1
    out = subprocess.check_output(
        [str(objdiff), "diff", "-u", unit, "-o", "-", "--format", "json", sym]
    )
    data = json.loads(out)
    left_syms = [s for s in data.get("left", {}).get("symbols", []) if s.get("name") == sym]
    right_syms = [s for s in data.get("right", {}).get("symbols", []) if s.get("name") == sym]
    if not left_syms or not right_syms:
        print(f"error: symbol {sym!r} not found in {unit}", file=sys.stderr)
        return 1
    ls = left_syms[0].get("instructions", [])
    rs = right_syms[0].get("instructions", [])
    print(f"=== {unit}:{sym} (left={len(ls)}, right={len(rs)}) ===")
    diffs = []
    for i in range(max(len(ls), len(rs))):
        li = ls[i] if i < len(ls) else {}
        ri = rs[i] if i < len(rs) else {}
        ld = li.get("diff_kind")
        rd = ri.get("diff_kind")
        if ld not in (None, "DIFF_NONE") or rd not in (None, "DIFF_NONE"):
            lt = li.get("instruction", {}).get("formatted", "")
            rt = ri.get("instruction", {}).get("formatted", "")
            diffs.append((i, lt, rt))
    if not diffs:
        print("  exact match (0 differing instructions)")
        return 0
    print(f"  {len(diffs)} differing row(s):")
    for i, lt, rt in diffs[:limit]:
        print(f"  {i:4d}  L: {lt:<40s} | R: {rt}")
    if len(diffs) > limit:
        print(f"  ... ({len(diffs) - limit} more; pass --limit {len(diffs)} to show all)")
    return 0


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("unit", nargs="?", help="objdiff unit name (e.g. main_rel/rel/main_rel/rob)")
    parser.add_argument("symbol", nargs="?", help="function symbol name (e.g. fn_1_92554)")
    parser.add_argument("--version", default="GFZE01", help="build version for report.json (default: GFZE01)")
    parser.add_argument("--limit", type=int, default=40, help="max differing rows to print (default: 40)")
    args = parser.parse_args(argv)
    if args.unit is None and args.symbol is None:
        return list_mismatches(args.version)
    if args.unit is None or args.symbol is None:
        parser.error("provide both UNIT and SYM, or neither to list mismatches from report.json")
    return diff_symbol(args.unit, args.symbol, args.limit)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
