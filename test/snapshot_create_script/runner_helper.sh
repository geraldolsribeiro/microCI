#!/usr/bin/env bash
set -euo pipefail
# set -x

# Shared runner for shell-script snapshot tests.
#
# Do not call this file directly in normal use. It is intended to be invoked by
# the per-snapshot run.sh wrappers (which are in turn executed by
# test_all.sh via the Makefile).
#
# Full command chain during CI/local runs:
#   make -C test snapshot_create_script_test
#     -> ./snapshot_create_script/test_all.sh
#       -> ./<plugin>/test.sh
#         -> ./runner_helper.sh <name> <input.yml> <expected.sh>
#
# It generates a script from a fixture, normalizes unstable parts, formats the
# output with shfmt, and compares it with the stored golden file.
# Usage: $0 <name> <input.yml> <expected.sh> [extra microCI args...]
if [[ $# -lt 3 ]]; then
  echo "Usage: $0 <name> <input.yml> <expected.sh> [extra microCI args...]" >&2
  exit 2
fi

name="$1"
input_rel="$2"
expected_rel="$3"
shift 3
extra_args=("$@")

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$script_dir/../.."
cd "$repo_root/test"

# Temporary workspace used to keep the comparison isolated and deterministic.
workdir=$(mktemp -d)
trap 'rm -rf "$workdir"' EXIT

cp "$input_rel" "$workdir/input.yml"
if [[ ${#extra_args[@]} -gt 0 ]]; then
  ../bin/microCI "${extra_args[@]}" -i "$workdir/input.yml" >"$workdir/out.sh"
else
  ../bin/microCI -i "$workdir/input.yml" >"$workdir/out.sh"
fi

# Adaptation #1:
# The microCI version was replaced by v9.99.9
#
# Adaptation #2:
# The way to generate random suffix is different from Linux to Mac:
# --name microci_create_pdf_presentation_from_markdown_$(head -c 8 /proc/sys/kernel/random/uuid) \
# --name microci_create_pdf_presentation_from_markdown_$(uuidgen | head -c 8) \
# Using the Linux command in MacOS test
#
# Adaptation #3:
# -    yq -r .steps[].name "input.yml" |
# +    yq -r .steps[].name "/var/folders/53/24yxp1tx4rgcp5km73xrh0580000gn/T/tmp.q0B7SJLVse/input.yml" |

normalize() {
  # Keep snapshots stable by removing runtime-only paths.
  sed -E 's#/tmp/tmp\.[^/]+/##g;' |
    sed -E "s/microCI v0.[0-9][0-9].[0-9]/microCI v9.99.9/" |
    sed -E 's/[[:space:]]*build: [A-Za-z0-9._-]+[[:space:]]*/build: TEST/' |
    sed -E "s#uuidgen \\| head -c 8#head -c 8 /proc/sys/kernel/random/uuid#" |
    sed -E "s#/var/folders/.*input.yml#input.yml#"
  # sed -E 's#/tmp/tmp\.[^/]+#<TMPDIR>#g; s#<TMPDIR>/input\.yml#<INPUT>#g; s#snapshot_create_script/[^" ]+/input\.yml#<INPUT>#g; s#[A-Za-z0-9_-]+//input\.yml#<INPUT>#g'
}

# Compare shell scripts structurally, not by whitespace or line wrapping.
normalize <"$expected_rel" | shfmt -i 2 -ci -sr >"$workdir/expected.norm"
normalize <"$workdir/out.sh" | shfmt -i 2 -ci -sr >"$workdir/out.norm"

if diff --color --unified "$workdir/expected.norm" "$workdir/out.norm"; then
  echo "[create script] PASS  $name"
  status=0
else
  echo "[create script] FAIL  $name"
  status=1
fi

if [[ ${SNAPSHOT_SUMMARY:-0} == 1 ]]; then
  echo "[create script] done   $name"
fi

exit "$status"
