#!/usr/bin/env bash
set -euo pipefail
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"
source ../../test_helpers.sh

cleanup() {
  rm -rf external fixture_src fixture.tar.gz
}
trap cleanup EXIT

setup_test() {
  rm -rf external
  # Archive members are 'sub/<file>'; strip-components 1 removes that level.
  mkdir -p fixture_src/sub
  printf 'file1 content\n' >fixture_src/sub/file1.txt
  printf 'file2 content\n' >fixture_src/sub/file2.txt
  printf 'unlisted\n' >fixture_src/sub/skipme.txt
  tar -czf fixture.tar.gz -C fixture_src sub
  rm -rf fixture_src
}

verify_runtime_output() {
  for f in file1 file2; do
    if [ ! -f "external/$f.txt" ]; then
      echo "FAIL: external/$f.txt was not extracted"
      return 1
    fi
  done
  if [ -e external/skipme.txt ]; then
    echo "FAIL: unlisted file skipme.txt was extracted"
    return 1
  fi
  grep -q 'file1 content' external/file1.txt || { echo "FAIL: unexpected content in file1.txt"; return 1; }
  grep -q 'file2 content' external/file2.txt || { echo "FAIL: unexpected content in file2.txt"; return 1; }
  find external/ -type f | sort >file.txt
  diff --color --unified file.txt file.ref
}

run_test_expect_success
