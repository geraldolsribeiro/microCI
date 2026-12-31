#!/usr/bin/env bash
set -euo pipefail
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"
source ../../test_helpers.sh

cleanup() {
  rm -rf external
}
trap cleanup EXIT

setup_test() {
  rm -rf external
}

verify_runtime_output() {
  if [ ! -f external/test/help.txt ]; then
    echo "FAIL: external/test/help.txt was not extracted"
    return 1
  fi
  # Only the listed file may be extracted: every other top-level folder of the
  # repository (docs/, src/, include/, ...) must be skipped.
  top="$(find external -mindepth 1 -maxdepth 1 | sort)"
  if [ "$top" != "external/test" ]; then
    echo "FAIL: expected only external/test at the top level, got:"
    echo "$top"
    return 1
  fi
  find external/ -type f | sort >file.txt
  diff --color --unified file.txt file.ref
}

run_test_expect_success
