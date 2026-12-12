"""Retail disassembly of one function, from the active split only.

Searches the `.s` files of the units listed in build/<version>/config.json, so orphaned
`.s` files left under build/*/asm by earlier splits (stale names, old unit paths) never answer.
"""

from __future__ import annotations

import json
import re

from .project import ROOT


def _unit_asm(version: str, module_name: str | None):
    build = ROOT / "build" / version
    config = json.loads((build / "config.json").read_text())
    if module_name in (None, "main"):
        for unit in config["units"]:
            yield build / "asm" / (unit["name"].rsplit(".", 1)[0] + ".s")
    for module in config["modules"]:
        if module_name not in (None, module["name"]):
            continue
        for unit in module["units"]:
            yield build / module["name"] / "asm" / (unit["name"].rsplit(".", 1)[0] + ".s")


def function_asm(symbol: str, version: str = "GFZE01") -> tuple[str, str] | None:
    """(asm path relative to the repo, the `.fn`..`.endfn` text) or None.
    `module:name` restricts the search to one module (`title:_epilog`; `main` is the DOL)."""
    module_name, _, name = symbol.rpartition(":")
    symbol = name
    start = re.compile(rf"^\.fn {re.escape(symbol)},", re.M)
    for path in _unit_asm(version, module_name or None):
        if not path.exists():
            continue
        text = path.read_text(errors="replace")
        m = start.search(text)
        if m:
            end = text.find(f".endfn {symbol}\n", m.start())
            end = len(text) if end < 0 else end + len(f".endfn {symbol}")
            return path.relative_to(ROOT).as_posix(), text[m.start():end]
    return None
