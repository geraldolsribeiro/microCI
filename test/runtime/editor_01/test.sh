#!/usr/bin/env bash
set -euo pipefail

# Per-test runtime wrapper for the embedded editor server.
#
# Flow:
# - start `microCI --editor` in the background
# - wait until the HTTP endpoint answers on 127.0.0.1:10000
# - verify the served page and the /index.html alias
# - stop the server via GET /stop and assert a clean exit
# - restart it and verify SIGINT also stops the server cleanly
#
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"

microci_bin="$script_dir/../../../bin/microCI"
url="http://127.0.0.1:10000/"
server_pid=""

stop_server() {
	[[ -n "$server_pid" ]] || return 0
	kill -INT "$server_pid" 2>/dev/null || true
	wait "$server_pid" 2>/dev/null || true
	server_pid=""
}
trap stop_server EXIT

wait_for_server() {
	local tries=50
	while ((tries > 0)); do
		if curl -fsS -o /dev/null "$url"; then
			return 0
		fi
		sleep 0.2
		tries=$((tries - 1))
	done
	echo "the editor server did not answer on $url" >&2
	return 1
}

verify_runtime_output() {
	local body
	body="$(curl -fsS "$url")"
	[[ "$body" == *"<title>microCI Editor</title>"* ]] || {
		echo "the served page does not contain the editor title" >&2
		return 1
	}
	curl -fsS -o /dev/null "$url"index.html || {
		echo "GET /index.html did not answer" >&2
		return 1
	}
}

# The server must stop itself after serving the /stop goodbye page.
verify_stop_endpoint() {
	local body status=0
	body="$(curl -fsS "${url}stop")" || {
		echo "GET /stop did not answer" >&2
		return 1
	}
	[[ "$body" == *"Goodbye!"* ]] || {
		echo "the /stop page does not contain the goodbye message" >&2
		return 1
	}
	wait "$server_pid" || status=$?
	server_pid=""
	[[ "$status" -eq 0 ]] || {
		echo "the editor server exited with status $status after /stop" >&2
		return 1
	}
}

# SIGINT must also stop the server and exit with status 0.
verify_sigint_shutdown() {
	kill -INT "$server_pid"
	local status=0
	wait "$server_pid" || status=$?
	server_pid=""
	[[ "$status" -eq 0 ]] || {
		echo "the editor server exited with status $status after SIGINT" >&2
		return 1
	}
}

if [[ ! -x "$microci_bin" ]]; then
	echo "binary not found: $microci_bin" >&2
	exit 1
fi

"$microci_bin" --editor >server.log 2>&1 &
server_pid=$!

if ! wait_for_server; then
	cat server.log
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

if ! verify_runtime_output; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

if ! verify_stop_endpoint; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

# Restart the server and cover the Ctrl-C shutdown path too.
"$microci_bin" --editor >server.log 2>&1 &
server_pid=$!

if ! wait_for_server; then
	cat server.log
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

if ! verify_sigint_shutdown; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

echo "[runtime] PASS  $test_name"
