#!/usr/bin/env bash
#
# Download the single-header dependencies into include/3rd/ at PINNED
# revisions and verify their SHA-256 checksums.
#
# Why: upstream "master"/"develop" branches are mutable -- a force-push
# or a breaking change upstream could silently change what microCI
# compiles against, or serve malicious content. Pinning to release tags
# (or an explicit commit SHA, for repos without releases) plus a
# checksum makes the build reproducible and tamper-evident.
#
# To upgrade a dependency: fetch the new revision, update URL and SHA
# below, and rebuild locally to verify API compatibility.

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"

# name | url | sha256 | destination (relative to repo root)
DEPENDENCIES=(
  "argh.h|https://raw.githubusercontent.com/adishavit/argh/v1.3.2/argh.h|aa271d85efe19fd02c4328cba062b167279bfaf20f8d85cc027602c5cc3d4a52|include/3rd/argh.h"
  "httplib.h|https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.71.0/httplib.h|46b65a60191ad2ece1b3e15288ee95c10929d22b965a08f8e61dc44a45e2b9b9|include/3rd/httplib.h"
  "inja.hpp|https://raw.githubusercontent.com/pantor/inja/v3.5.0/single_include/inja/inja.hpp|5f3d3a54e49a9ef256969e8e1db067fae618e1049e749d0ea814bb26ce7f364b|include/3rd/inja.hpp"
  "inicpp.h|https://raw.githubusercontent.com/Rookfighter/inifile-cpp/7bb1ec3534768e0d1fd9893d01027468b72af5ec/include/inicpp.h|27193b41115ab77ef73b3212c0a052c052232cae5a15c857fb28759329bb2f69|include/3rd/inicpp.h"
  "json.hpp|https://raw.githubusercontent.com/nlohmann/json/v3.12.0/single_include/nlohmann/json.hpp|aaf127c04cb31c406e5b04a63f1ae89369fccde6d8fa7cdda1ed4f32dfc5de63|include/3rd/nlohmann/json.hpp"
)

mkdir -p "$ROOT/include/3rd/nlohmann"

fetch() {
  if command -v wget >/dev/null 2>&1; then
    wget -qO "$1" "$2"
  else
    curl -fsSL -o "$1" "$2"
  fi
}

status=0
for entry in "${DEPENDENCIES[@]}"; do
  IFS='|' read -r name url sha dest_rel <<< "$entry"
  dest="$ROOT/$dest_rel"
  mkdir -p "$(dirname "$dest")"
  tmp="$(mktemp)"
  echo "Fetching $name"
  if ! fetch "$tmp" "$url"; then
    echo "::error::Failed to download $name from $url"
    rm -f "$tmp"
    status=1
    continue
  fi
  if ! echo "$sha  $tmp" | sha256sum -c --status -; then
    echo "::error::Checksum mismatch for $name"
    echo "::error::  expected: $sha"
    echo "::error::  actual:   $(sha256sum "$tmp" | cut -d' ' -f1)"
    rm -f "$tmp"
    status=1
    continue
  fi
  mv "$tmp" "$dest"
  echo "  ok  $(sha256sum "$dest" | cut -c1-16)…  $name"
done

exit "$status"