#!/usr/bin/env bash
# Build an upstream PR branch and verify it at its exact head, then push it to the fork.
#
#   tools/pr_branch.sh [--no-push] BASE BRANCH COMMIT...
#
# BASE: upstream/main, or the head of the PR this one stacks on. COMMIT...: local commits to
# cherry-pick, oldest first. Refuses commits touching fork-only files. In a throwaway worktree
# (orig/ and the downloaded build tools linked in): USA configure + ninja, dtk shasum 16/16,
# fzgx lint, Japan/PAL configure. Prints the verified SHA; the worktree is removed on exit.
set -euo pipefail
FORK_ONLY='^(AGENTS\.md|CLAUDE\.md|docs/FLEET\.md|docs/MANUAL\.md|docs/AGENT_REFERENCE\.md|tools/fleet_integrator\.py|tools/pr_branch\.sh|tools/sdk_run\.sh|tools/sync_upstream\.sh|\.github/workflows/build\.yml)$'

push=1
[ "${1:-}" = "--no-push" ] && { push=0; shift; }
[ $# -ge 3 ] || { sed -n '2,9p' "$0"; exit 2; }
base=$1 branch=$2; shift 2
root=$(git rev-parse --show-toplevel)

for c in "$@"; do
  bad=$(git -C "$root" diff-tree --no-commit-id --name-only -r "$c" | grep -E "$FORK_ONLY" || true)
  [ -z "$bad" ] || { echo "$c touches fork-only files: $bad" >&2; exit 1; }
done

wt=$(mktemp -d /tmp/prbranch.XXXXXX)
done=0
cleanup() {
  git -C "$root" worktree remove --force "$wt" >/dev/null 2>&1 || true
  # a failed run leaves no branch behind, so the same command can be rerun
  [ $done = 1 ] || git -C "$root" branch -D "$branch" >/dev/null 2>&1 || true
}
trap cleanup EXIT
git -C "$root" worktree add -q -b "$branch" "$wt" "$base"
cd "$wt"
ln -s "$root/orig" orig
mkdir -p build
for d in tools compilers binutils; do ln -s "$root/build/$d" "build/$d"; done
git cherry-pick "$@" >/dev/null

python3 configure.py --version GFZE01 >/dev/null
out=$(ninja 2>&1) || { printf '%s\n' "$out" | tail -20 >&2; exit 1; }
printf '%s\n' "$out" | grep -q '16 files OK' || { echo "GFZE01: build did not end with 16 files OK" >&2; exit 1; }
ok=$(build/tools/dtk shasum -c config/GFZE01/build.sha1 | grep -c ': OK$' || true)
[ "$ok" = 16 ] || { echo "dtk shasum: $ok/16" >&2; exit 1; }
lint=$(uv run tools/fzgx.py lint 2>&1) || { printf '%s\n' "$lint" | tail -5 >&2; exit 1; }
for v in GFZJ01 GFZP01; do python3 configure.py --version "$v" >/dev/null; done

head=$(git rev-parse HEAD)
done=1
echo "verified $branch at $head: GFZE01 16 files OK, dtk shasum 16/16, lint 0, GFZJ01/GFZP01 configure"
if [ $push = 1 ]; then
  git push -q origin "$branch"
  remote=$(git ls-remote origin "refs/heads/$branch" | cut -f1)
  [ "$remote" = "$head" ] || { echo "remote $branch is $remote, expected $head" >&2; exit 1; }
  echo "pushed origin/$branch = $head"
fi
