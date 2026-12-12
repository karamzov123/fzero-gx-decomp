#!/usr/bin/env python3
"""Fetch a donor decomp at the revision our SDK imports were taken from.

  uv run tools/donors_fetch.py SDK [--revision SHA] [--dest DIR]

SDK is a key of state/sdkimports/donors.json (`sdk` field of the import records). The default
revision is the one most import records of that SDK name; the default destination is
build/tools/SDK, the root `fzgx sourcealign`/`sdkimport` look in. A shallow fetch of one commit.
Donor source is a reference: copy nothing from it except through the importer's provenance path.
"""
import argparse
import collections
import json
import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
STATE = ROOT / 'state/sdkimports'


def default_revision(sdk):
    counts = collections.Counter()
    for f in STATE.glob('*.json'):
        if f.name == 'donors.json':
            continue
        data = json.loads(f.read_text())
        if isinstance(data, dict):
            counts.update(v['revision'] for v in data.values()
                          if isinstance(v, dict) and v.get('sdk') == sdk and v.get('revision'))
    return counts.most_common(1)[0][0] if counts else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('sdk')
    ap.add_argument('--revision')
    ap.add_argument('--dest')
    a = ap.parse_args()
    donors = json.loads((STATE / 'donors.json').read_text())
    if a.sdk not in donors:
        sys.exit(f'{a.sdk}: not in state/sdkimports/donors.json ({", ".join(sorted(donors))})')
    rev = a.revision or default_revision(a.sdk)
    if not rev:
        sys.exit(f'{a.sdk}: no import record names a revision; pass --revision')
    dest = pathlib.Path(a.dest) if a.dest else ROOT / 'build/tools' / a.sdk
    git = lambda *args: subprocess.run(['git', '-C', str(dest), *args], check=True)
    if not (dest / '.git').exists():
        dest.mkdir(parents=True, exist_ok=True)
        git('init', '-q')
        git('remote', 'add', 'origin', donors[a.sdk]['repo'])
    git('fetch', '-q', '--depth', '1', 'origin', rev)
    git('-c', 'advice.detachedHead=false', 'switch', '-q', '--detach', 'FETCH_HEAD')
    print(f'{a.sdk} {rev} -> {dest.relative_to(ROOT) if dest.is_relative_to(ROOT) else dest}')


if __name__ == '__main__':
    main()
