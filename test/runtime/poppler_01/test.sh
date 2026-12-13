#!/usr/bin/env bash
set -euo pipefail

# Per-test runtime wrapper for the poppler workflow (bash step running the
# intmain/microci_poppler image with pdftoppm).
#
# Flow:
# - run microCI | bash using the local wrapper
# - verify the runtime output in a dedicated helper function
# - return from helpers, exit from top-level flow
#
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"

run_microci() {
  microci_cmd='../../../bin/microCI | bash'
  "$script_dir/../runner_helper.sh" "$test_name" "$microci_cmd"
}

verify_runtime_output() {
  diff --color --unified output.txt output.ref
  # The conversion must produce a non-empty JPG image.
  [[ -s out.jpg ]] || { echo "out.jpg is missing or empty" >&2; return 1; }
}

rm -f output.txt out.jpg

if ! run_microci; then
  echo "[runtime] FAIL  $test_name"
  exit 1
fi

if ! verify_runtime_output; then
  echo "[runtime] FAIL  $test_name"
  exit 1
fi

echo "[runtime] PASS  $test_name"