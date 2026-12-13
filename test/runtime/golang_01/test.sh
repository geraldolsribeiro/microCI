#!/usr/bin/env bash
set -euo pipefail

# Per-test runtime wrapper for the golang plugin.
#
# Runs the pipeline (gofmt check, go vet, go test, build + run) through
# microCI inside docker (default image golang:latest) and compares the
# captured output against output.ref.
#
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"

run_microci() {
  microci_cmd='../../../bin/microCI | bash'
  "$script_dir/../runner_helper.sh" "$test_name" "$microci_cmd"
}

verify_runtime_output() {
  diff --color --unified output.ref output.txt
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