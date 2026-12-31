#!/usr/bin/env bash
set -euo pipefail
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"
source ../../test_helpers.sh

# Local HTTP server used by the url fetch variant. The generated container
# runs with --network host, so 127.0.0.1 reaches this server.
PORT=47653
server_pid=""

cleanup() {
  if [ -n "$server_pid" ]; then
    kill "$server_pid" 2>/dev/null || true
  fi
  rm -rf external url_fixture.txt
}
trap cleanup EXIT

setup_test() {
  rm -rf external
  printf 'microci url fixture\n' >url_fixture.txt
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
  if [ ! -f external/url_fixture.txt ]; then
    echo "FAIL: external/url_fixture.txt was not downloaded"
    return 1
  fi
  if ! grep -q 'microci url fixture' external/url_fixture.txt; then
    echo "FAIL: unexpected content in external/url_fixture.txt"
    return 1
  fi
  find external/ -type f | sort >file.txt
  diff --color --unified file.txt file.ref
}

run_test_expect_success
