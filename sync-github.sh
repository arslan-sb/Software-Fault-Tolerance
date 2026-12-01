#!/usr/bin/env bash
# Publish this folder to GitHub as one repo, without touching the labs' own
# git repos (each lab keeps its own .git and GitLab remote).
#
# - Top-level files here (README, this script, ...) are taken from disk.
# - Every subfolder that is its own git repo is included as the content of its
#   latest *commit* (HEAD), so only what you've committed to the lab shows up.
#   Uncommitted lab changes are skipped (with a warning).
# - Parent repo lives in .github-mirror.git (a separate git dir, so it never
#   interferes with the labs).
#
# Usage: ./sync-github.sh            # build a snapshot commit and push
#        ./sync-github.sh --no-push  # only build the commit
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GIT_DIR_P="$ROOT/.github-mirror.git"
REMOTE_URL="git@github.com:arslan-sb/Software-Fault-Tolerance.git"
BRANCH=main

# IDX is only set for mirror commands, never for git run inside the labs.
IDX=""
g() { GIT_INDEX_FILE="$IDX" git --git-dir="$GIT_DIR_P" --work-tree="$ROOT" "$@"; }

if [[ ! -d "$GIT_DIR_P" ]]; then
  git init -q --bare "$GIT_DIR_P"
  git --git-dir="$GIT_DIR_P" config core.bare false
  git --git-dir="$GIT_DIR_P" remote add origin "$REMOTE_URL"
  git --git-dir="$GIT_DIR_P" symbolic-ref HEAD "refs/heads/$BRANCH"
fi
# Never publish the mirror's own git dir.
grep -qxF '/.github-mirror.git/' "$GIT_DIR_P/info/exclude" 2>/dev/null ||
  echo '/.github-mirror.git/' >> "$GIT_DIR_P/info/exclude"

IDX="$(mktemp -u)"
trap 'rm -f "$IDX"' EXIT

g read-tree --empty
# Top-level files from disk; nested repos are staged as gitlinks (mode 160000).
g -c advice.addEmbeddedRepo=false add -A . 2> >(grep -v "embedded git repository" >&2)

summary=()
while IFS=$'\t' read -r meta path; do
  [[ "$meta" == 160000* ]] || continue
  lab="$ROOT/$path"
  if [[ -n "$(git -C "$lab" status --porcelain)" ]]; then
    echo "warning: $path has uncommitted changes; only its last commit is published" >&2
  fi
  ref="refs/labs/$path"
  g fetch -q --no-tags "$lab" "+HEAD:$ref"
  g update-index --force-remove "$path"
  g read-tree --prefix="$path/" "$ref^{tree}"
  summary+=("$path@$(git -C "$lab" rev-parse --short HEAD)")
done < <(g ls-files -s)

tree="$(g write-tree)"
parent="$(g rev-parse -q --verify "refs/heads/$BRANCH" || true)"

if [[ -n "$parent" && "$(g rev-parse "$parent^{tree}")" == "$tree" ]]; then
  echo "No changes since last sync."
else
  msg="Sync: ${summary[*]:-top-level files}"
  commit="$(g commit-tree "$tree" ${parent:+-p "$parent"} -m "$msg")"
  g update-ref "refs/heads/$BRANCH" "$commit"
  echo "Committed $(g rev-parse --short "$commit"): $msg"
fi

if [[ "${1:-}" != "--no-push" ]]; then
  g push origin "$BRANCH"
fi
