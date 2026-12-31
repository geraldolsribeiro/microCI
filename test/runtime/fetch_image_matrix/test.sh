#!/usr/bin/env bash
set -euo pipefail
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"
source ../../test_helpers.sh

# Migration gate: every fetch variant must produce identical results on the
# legacy Bitnami git image and on the new microCI git image, before the
# default image migration is approved.
#
# SSH-based remotes (git@host:..., ssh://...) are intentionally not covered
# here: a runtime SSH fetch would need real credentials and an SSH endpoint.
# They are covered at generation level by test/snapshot_create_script/fetch
# (GIT_SSH_COMMAND, /.microCI_ssh volume mount, known_hosts).
IMAGES=("bitnamilegacy/git:latest" "intmain/microci_git:latest")
PORT=47653
server_pid=""

cleanup() {
  if [ -n "$server_pid" ]; then
    kill "$server_pid" 2>/dev/null || true
  fi
  rm -rf matrix_out fixture_src fixture.git seed_work url_fixture.txt \
    fixture.tar.gz .microCI.yml .microCI_fetch_tmp
}
trap cleanup EXIT

setup_test() {
  command -v python3 >/dev/null 2>&1 || { echo "FAIL: python3 is required"; exit 1; }
  rm -rf matrix_out
  printf 'microci url fixture\n' >url_fixture.txt
  # Archive members are 'sub/<file>'; strip-components 1 removes that level.
  mkdir -p fixture_src/sub
  printf 'file1 content\n' >fixture_src/sub/file1.txt
  printf 'file2 content\n' >fixture_src/sub/file2.txt
  tar -czf fixture.tar.gz -C fixture_src sub
  rm -rf fixture_src
  git init -q --bare fixture.git
  git init -q seed_work
  git -C seed_work -c user.email=test@microci.local -c user.name=microci commit -q --allow-empty -m init
  printf 'microci seed\n' >seed_work/seed.txt
  git -C seed_work add seed.txt
  git -C seed_work -c user.email=test@microci.local -c user.name=microci commit -q -m seed
  git -C seed_work branch -M master
  git -C seed_work push -q ../fixture.git master
  # Kill any orphaned test server still holding the port (e.g. from a
  # previously interrupted run), then start a fresh one.
  pkill -f "http.server $PORT" 2>/dev/null || true
  sleep 0.2
  python3 -m http.server "$PORT" --bind 127.0.0.1 --directory "$script_dir" >/dev/null 2>&1 &
  server_pid=$!
  # Wait until the server answers with our fixture (content-checked, so a
  # stale server serving a different directory cannot pass this loop).
  for _ in $(seq 1 50); do
    curl -sf "http://127.0.0.1:$PORT/url_fixture.txt" 2>/dev/null | grep -q 'microci url fixture' && break
    sleep 0.1
  done
}

verify_runtime_output() {
  local image sanitized
  for image in "${IMAGES[@]}"; do
    sanitized="$(printf '%s' "$image" | tr -c 'a-zA-Z0-9' '_')"
    sed "s|__MICROCI_TEST_IMAGE__|$image|" .microCI_matrix.yml >.microCI.yml
    rm -rf matrix_out
    if ! run_microci >"run_${sanitized}.log" 2>&1; then
      echo "FAIL: fetch pipeline failed with image $image"
      tail -n 30 "run_${sanitized}.log"
      return 1
    fi
    find matrix_out -type f | sort >"found_${sanitized}.txt"
    if ! diff --color --unified file.ref "found_${sanitized}.txt"; then
      echo "FAIL: file list mismatch with image $image"
      return 1
    fi
    echo "OK: $image produced the expected file list"
  done
}

setup_test

if verify_runtime_output; then
  echo "[runtime] PASS  $test_name"
  exit 0
fi

echo "[runtime] FAIL  $test_name"
exit 1
