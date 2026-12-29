#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"

cleanup() {
  rm -rf node_modules package-lock.json typescript.txt output.txt
}
trap cleanup EXIT

run_microci() {
  microci_cmd='../../../bin/microCI | bash'
  "$script_dir/../runner_helper.sh" "$test_name" "$microci_cmd"
}

verify_runtime_output() {
  diff --color --unified output.ref output.txt && grep -Eq '^Version [0-9]+\.' typescript.txt
}

rm -f output.txt typescript.txt

if ! run_microci; then
  echo "[runtime] FAIL  $test_name"
  exit 1
fi

if ! verify_runtime_output; then
  echo "[runtime] FAIL  $test_name"
  exit 1
fi

echo "[runtime] PASS  $test_name"
