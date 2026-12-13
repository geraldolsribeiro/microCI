#!/usr/bin/env bash
set -euo pipefail

# Per-test runtime wrapper.
#
# Keep this file small and easy to customize per plugin. Future runtime tests
# can replace the placeholder assertions with plugin-specific checks without
# changing the shared runner.
#
# Flow:
# - run microCI | bash using the local wrapper
# - verify the runtime output in a dedicated helper function
# - return from helpers, exit from top-level flow
# - this is the default success-oriented skeleton for cpp_01
#
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"

run_microci() {
  microci_cmd='../../../bin/microCI | bash'
  "$script_dir/../runner_helper.sh" "$test_name" "$microci_cmd"
}

verify_runtime_output() {
  # Compiler name/version varies per machine (e.g. GCC 14.2 vs 13.2);
  # compare with version numbers normalized to X.Y
  normalize_versions() { sed -E 's/(GCC|Clang) [0-9]+(\.[0-9]+)*/\1 X.Y/g'; }

  diff --color --unified <(normalize_versions <output.txt) <(normalize_versions <output.ref)
}

rm -f output.txt

if ! run_microci; then
  echo "[runtime] FAIL  $test_name"
  exit 1
fi

if ! verify_runtime_output; then
  echo "[runtime] FAIL  $test_name"
  exit 1
fi

echo "[runtime] PASS  $test_name"
