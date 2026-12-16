#!/usr/bin/env bash
#
# Settle issues fixed by a released tag: scan the commits between the
# previous tag and the given tag for closing keywords (Closes/Fixes/
# Resolves #N) and close the referenced issues with a comment pointing
# at the release.
#
# Usage: TAG=v0.55.0 [DRY_RUN=1] bash .github/scripts/settle-released-issues.sh
#
# Requires the gh CLI authenticated with `issues: write` (GH_TOKEN).

set -euo pipefail

: "${TAG:?TAG must be set (e.g. v0.55.0)}"
REPO="${REPO:-geraldolsribeiro/microCI}"
DRY_RUN="${DRY_RUN:-0}"

git fetch --tags --quiet 2>/dev/null || true

# Previous tag reachable from the tagged commit (annotated tags included).
PREV="$(git describe --tags --abbrev=0 "${TAG}^{}" 2>/dev/null || true)"
if [ "$PREV" = "$TAG" ]; then
  PREV=""
fi
if [ -n "$PREV" ]; then
  RANGE="${PREV}..${TAG}^{}"
else
  RANGE="${TAG}^{}"
fi

echo "Scanning ${RANGE} for issue references"

found=0
closed=0

for sha in $(git log "$RANGE" --reverse --format=%H); do
  subject="$(git log -1 --format=%s "$sha")"
  body="$(git log -1 --format=%b "$sha")"
  short="$(git log -1 --format=%h "$sha")"

  # Closing keyword near a #N reference, e.g. "Closes #12",
  # "fixes #12 and #13", "resolved #12, see also".
  refs="$(printf '%s\n%s\n' "$subject" "$body" \
    | grep -oiE '(clos(es|ed)?|fix(es|ed)?|resolv(e|es|ed))[^#]{0,120}#[0-9]+[^#]{0,60}(#[0-9]+[^#]{0,60}){0,4}' \
    | grep -oE '#[0-9]+' | tr -d '#' | sort -un || true)"
  [ -z "$refs" ] && continue

  for n in $refs; do
    found=$((found + 1))
    if [ "$DRY_RUN" = "1" ]; then
      echo "[dry-run] #${n} referenced by ${short} (\"${subject}\")"
      continue
    fi
    # Skip pull requests and already-closed issues.
    info="$(gh api "repos/${REPO}/issues/${n}" --jq '[.pull_request != null, .state] | @tsv' 2>/dev/null || true)"
    if [ -z "$info" ]; then
      echo "::warning::issue #${n}: not found"
      continue
    fi
    is_pr="$(printf '%s' "$info" | cut -f1)"
    state="$(printf '%s' "$info" | cut -f2)"
    if [ "$is_pr" = "true" ]; then
      echo "skip #${n}: is a pull request"
      continue
    fi
    if [ "$state" = "closed" ]; then
      echo "skip #${n}: already closed"
      continue
    fi
    gh issue close "$n" \
      --repo "$REPO" \
      --comment "Closed: fixed in \`${short}\` and shipped with release ${TAG}."
    echo "closed #${n} (fixed in ${short}, released as ${TAG})"
    closed=$((closed + 1))
  done
done

echo "Done: ${found} reference(s) found, ${closed} issue(s) closed."