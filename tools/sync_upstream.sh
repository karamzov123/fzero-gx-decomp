#!/usr/bin/env bash
# Merge upstream/main into local main, keeping the fork's steering files and listing what upstream
# changed in them, then gate the merge (USA build, 16 hashes, lint) before committing it.
#
#   tools/sync_upstream.sh
#
# Fork steering files (STEERING below) are restructured on this fork: CLAUDE.md is short and
# points into docs/AGENT_REFERENCE.md. On a conflict in one of them the fork's version is kept,
# and upstream's change to the file is written to .fzgx/sync/<name>.upstream.diff: port each new
# rule into docs/AGENT_REFERENCE.md (tooling, laws) or CLAUDE.md (owner rules), then commit.
#
# Upstream merges our PRs from branches tools/pr_branch.sh rebuilt, so their commits differ from
# ours and a plain merge conflicts with work upstream already has. When a merged PR head equals a
# local commit L outside the fork-only files, the merge takes upstream's tree, the fork-only files
# from main, and main's changes since L applied on top (a 3-way apply).
# Any other conflict stops the script with the merge left in progress for manual resolution.
# Exit: 0 merged and committed (or already up to date), 1 gate failed (merge left uncommitted),
# 2 conflicts outside the steering files.
set -euo pipefail
STEERING=(CLAUDE.md AGENTS.md docs/MANUAL.md docs/FLEET.md tools/fleet_integrator.py)
# Files only this fork carries (tools/pr_branch.sh refuses them in PRs).
FORK=(AGENTS.md CLAUDE.md docs/FLEET.md docs/MANUAL.md docs/AGENT_REFERENCE.md tools/fleet_integrator.py
      tools/pr_branch.sh tools/sync_upstream.sh .github/workflows/build.yml)

# Newest local commit whose tree, outside the fork-only files, equals a PR head upstream merged.
rebuilt_pr_base() {
  python3 - "${FORK[@]}" <<'PY'
import hashlib, subprocess, sys
fork = set(sys.argv[1:])
git = lambda *a: subprocess.run(['git', *a], capture_output=True, text=True, check=True).stdout
def key(c):
    rows = [l for l in git('ls-tree', '-r', c).splitlines() if l.split('\t', 1)[1] not in fork]
    return hashlib.sha1('\n'.join(rows).encode()).hexdigest()
heads = {key(p.split()[1]) for p in git('log', '--merges', '--format=%P', 'upstream/main', '^HEAD').splitlines()
         if len(p.split()) > 1}
print(next((c for c in git('rev-list', 'HEAD', '^upstream/main').split() if key(c) in heads), ''))
PY
}

root=$(git rev-parse --show-toplevel)
cd "$root"
[ "$(git symbolic-ref --short HEAD)" = main ] || { echo "check out main first" >&2; exit 2; }
git fetch -q upstream
base=$(git merge-base HEAD upstream/main)
if git merge-base --is-ancestor upstream/main HEAD; then
  echo "already contains upstream/main ($(git rev-parse --short upstream/main))"; exit 0
fi
echo "merging $(git rev-list --count HEAD..upstream/main) upstream commit(s) up to $(git rev-parse --short upstream/main)"

mkdir -p .fzgx/sync
rm -f .fzgx/sync/*.upstream.diff
for f in "${STEERING[@]}"; do
  if ! git diff --quiet "$base" upstream/main -- "$f"; then
    git diff "$base" upstream/main -- "$f" > ".fzgx/sync/$(basename "$f").upstream.diff"
  fi
done

git merge --no-ff --no-commit upstream/main >/dev/null 2>&1 || true
for f in "${STEERING[@]}"; do
  if git ls-files -u -- "$f" | grep -q .; then
    git show ":2:$f" > "$f"   # the fork's side of the conflict
    git add -- "$f"
    echo "kept the fork's $f (conflict)"
  fi
done
left=$(git diff --name-only --diff-filter=U)
if [ -n "$left" ]; then
  pr=$(rebuilt_pr_base)
  if [ -z "$pr" ]; then
    echo "conflicts outside the steering files; resolve, gate and commit by hand:" >&2
    printf '  %s\n' $left >&2
    exit 2
  fi
  git merge --abort
  echo "upstream merged a rebuilt PR equal to $(git rev-parse --short "$pr"); applying main's changes since it"
  head=$(git rev-parse HEAD)
  git merge --no-ff --no-commit -s ours -m "Merge upstream/main into main

Upstream holds a rebuilt PR equal to $(git rev-parse --short "$pr"): upstream's tree, the fork-only files,
and main's changes since it." upstream/main >/dev/null 2>&1
  git read-tree -u --reset upstream/main
  exclude=()
  for f in "${FORK[@]}"; do
    exclude+=(":(exclude)$f")
    if git cat-file -e "$head:$f" 2>/dev/null; then git checkout -q "$head" -- "$f"
    else git rm -q --ignore-unmatch -- "$f"; fi
  done
  if ! git diff --quiet "$pr" "$head" -- . "${exclude[@]}" &&
     ! git diff --binary "$pr" "$head" -- . "${exclude[@]}" | git apply --3way --index 2>/dev/null; then
    echo "main's changes since $(git rev-parse --short "$pr") conflict with upstream; resolve, gate and commit by hand:" >&2
    git diff --name-only --diff-filter=U | sed 's/^/  /' >&2
    exit 2
  fi
fi

for v in GFZJ01 GFZP01; do
  python3 configure.py --version "$v" >/dev/null || { echo "$v configure failed; merge left uncommitted" >&2; exit 1; }
done
python3 configure.py --version GFZE01 >/dev/null
out=$(ninja 2>&1) || { printf '%s\n' "$out" | tail -20 >&2; echo "build failed; merge left uncommitted" >&2; exit 1; }
printf '%s\n' "$out" | grep -q '16 files OK' || { echo "build did not end with 16 files OK; merge left uncommitted" >&2; exit 1; }
lint=$(uv run tools/fzgx.py lint 2>&1) || { printf '%s\n' "$lint" | tail -10 >&2; echo "lint failed; merge left uncommitted" >&2; exit 1; }
git commit -q --no-edit
echo "merged as $(git rev-parse --short HEAD): GFZE01 16 files OK, lint 0, GFZJ01/GFZP01 configure"

diffs=(.fzgx/sync/*.upstream.diff)
if [ -e "${diffs[0]}" ]; then
  echo "upstream changed fork steering files; port their new rules (docs/AGENT_REFERENCE.md or CLAUDE.md):"
  for d in "${diffs[@]}"; do echo "  $d ($(grep -c '^+[^+]' "$d") added lines)"; done
fi
