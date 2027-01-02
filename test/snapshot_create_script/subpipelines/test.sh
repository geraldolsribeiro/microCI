#!/usr/bin/env bash
set -euo pipefail

# Snapshot test for the 'subpipelines' orchestration feature.
#
# Unlike the other snapshot tests, this fixture references external
# sub-directories (child_a/, child_b/, nested/) through the top-level
# 'subpipelines:' key, and microCI validates that they exist at generation
# time. The shared runner_helper.sh isolates only input.yml, so this wrapper
# builds an isolated workspace that also contains the sub-directory fixtures.
#
# Chain: make -C test -> snapshot_create_script/test_all.sh -> ./test.sh

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd "$script_dir/../../.." && pwd)"
name="subpipelines"

# Isolated workspace so generation never touches the repository.
workdir=$(mktemp -d)
trap 'rm -rf "$workdir"' EXIT

# Copy the orchestrator config plus every sub-directory fixture (any folder
# that carries its own .microCI.yml, e.g. child_a/, child_b/, nested/).
cp "$script_dir/input.yml" "$workdir/input.yml"
for fixture_dir in "$script_dir"/*/; do
  [[ -f "$fixture_dir/.microCI.yml" ]] && cp -R "$fixture_dir" "$workdir/"
done

"$repo_root/bin/microCI" -i "$workdir/input.yml" >"$workdir/out.sh"

# Same normalization rules as runner_helper.sh (stable version/build strings,
# no runtime-only absolute paths), then a structural shell comparison.
normalize() {
  sed -E 's#/tmp/tmp\.[^/]+/##g;' |
    sed -E "s/microCI v0.[0-9][0-9].[0-9]/microCI v9.99.9/" |
    sed -E 's/[[:space:]]*build: [A-Za-z0-9._-]+[[:space:]]*/build: TEST/' |
    sed -E "s#uuidgen \| head -c 8#head -c 8 /proc/sys/kernel/random/uuid#" |
    sed -E "s#/var/folders/.*input.yml#input.yml#"
}

normalize <"$script_dir/expected.sh" | shfmt -i 2 -ci -sr >"$workdir/expected.norm"
normalize <"$workdir/out.sh" | shfmt -i 2 -ci -sr >"$workdir/out.norm"

if diff --color --unified "$workdir/expected.norm" "$workdir/out.norm"; then
  echo "[create script] PASS  $name"
  exit 0
else
  echo "[create script] FAIL  $name"
  exit 1
fi