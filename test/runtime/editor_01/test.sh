#!/usr/bin/env bash
set -euo pipefail

# Per-test runtime wrapper for the embedded editor server.
#
# Flow:
# - start `microCI --editor` in the background
# - wait until the HTTP endpoint answers on 127.0.0.1:10000
# - verify the served page and the /index.html alias
# - stop the server via GET /stop and assert a clean exit
# - restart it against a fixture pipeline file and exercise the API v1
#   routes (token gate, session, config GET/PUT with optimistic concurrency,
#   validate), then verify SIGINT also stops the server cleanly
#
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"

microci_bin="$script_dir/../../../bin/microCI"
url="http://127.0.0.1:10000/"
server_pid=""
fixture_name="fixture.microCI.yml"
fixture_source='microciVersion: "1"
steps: []
name: fixture
'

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

start_server() {
	"$microci_bin" --editor "$@" >server.log 2>&1 &
	server_pid=$!
	if ! wait_for_server; then
		cat server.log
		return 1
	fi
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

# The session token is injected into the served page as the bootstrap
# fragment; scrape it back out for the API calls.
extract_token() {
	local body
	body="$(curl -fsS "$url")"
	printf '%s' "$body" |
		grep -o 'mode=embedded&token=[0-9a-f]*' |
		head -1 |
		sed 's/.*token=//'
}

verify_api_routes() {
	local token revision code body
	token="$(extract_token)"
	[[ -n "$token" ]] || {
		echo "the served page does not contain the embedded token" >&2
		return 1
	}

	# Without the session token the API must refuse.
	code="$(curl -s -o /dev/null -w '%{http_code}' "${url}api/v1/session")"
	[[ "$code" == "401" ]] || {
		echo "GET /api/v1/session without a token answered $code, want 401" >&2
		return 1
	}

	# Session advertises the fixture file as writable.
	body="$(curl -fsS "${url}api/v1/session" -H "X-microCI-Token: $token")"
	[[ "$body" == *'"canSave":true'* && "$body" == *'"readOnly":false'* ]] || {
		echo "the session does not advertise a writable fixture: $body" >&2
		return 1
	}

	# Config GET serves the file with an ETag revision.
	curl -fsS -D api_headers.txt -o api_config.json "${url}api/v1/config" \
		-H "X-microCI-Token: $token" || {
		echo "GET /api/v1/config did not answer" >&2
		return 1
	}
	grep -q '"revision"' api_config.json || {
		echo "GET /api/v1/config did not return a revision" >&2
		return 1
	}
	revision="$(sed -n 's/^[Ee][Tt]ag: *//p' api_headers.txt | tr -d '\r\n')"
	[[ -n "$revision" ]] || {
		echo "GET /api/v1/config did not echo the revision as ETag" >&2
		return 1
	}

	# Saves without If-Match must be refused; stale revisions must conflict.
	code="$(curl -s -o /dev/null -w '%{http_code}' -X PUT "${url}api/v1/config" \
		-H "X-microCI-Token: $token" -d '{"source":"x"}')"
	[[ "$code" == "428" ]] || {
		echo "PUT /api/v1/config without If-Match answered $code, want 428" >&2
		return 1
	}
	code="$(curl -s -o /dev/null -w '%{http_code}' -X PUT "${url}api/v1/config" \
		-H "X-microCI-Token: $token" -H 'If-Match: W/"stale"' -d '{"source":"x"}')"
	[[ "$code" == "412" ]] || {
		echo "PUT /api/v1/config with a stale revision answered $code, want 412" >&2
		return 1
	}

	# Validate stays permissive (the editor validates client side).
	body="$(curl -fsS -X POST "${url}api/v1/validate" -H "X-microCI-Token: $token" -d '{"source":"x"}')"
	[[ "$body" == *'"ok":true'* ]] || {
		echo "POST /api/v1/validate did not answer ok: $body" >&2
		return 1
	}

	# A conditional save lands on disk and backs the previous content up.
	printf '{"source":"%s"}' 'microciVersion: \"1\"\nsteps: []\nsavedBy: api\n' >api_body.json
	curl -fsS -X PUT "${url}api/v1/config" \
		-H "X-microCI-Token: $token" -H "If-Match: $revision" --data-binary @api_body.json \
		-o api_save.json || {
		echo "the conditional save did not answer" >&2
		return 1
	}
	body="$(cat api_save.json)"
	[[ "$body" == *'"unchanged":false'* ]] || {
		echo "the conditional save did not report a change: $body" >&2
		return 1
	}
	[[ -f "$fixture_name.bak" ]] || {
		echo "the conditional save did not keep a backup" >&2
		return 1
	}
	grep -q "savedBy: api" "$fixture_name" || {
		echo "the conditional save did not reach the fixture file" >&2
		return 1
	}

	# Saving the same content again is a no-op that keeps the revision.
	local saved_revision
	saved_revision="$(sed -n 's/^[Ee][Tt]ag: *//p' <(curl -fsS -D - -o /dev/null "${url}api/v1/config" -H "X-microCI-Token: $token") | tr -d '\r\n')"
	[[ -n "$saved_revision" ]] || {
		echo "the post-save revision is empty" >&2
		return 1
	}
	body="$(curl -fsS -X PUT "${url}api/v1/config" \
		-H "X-microCI-Token: $token" -H "If-Match: $saved_revision" --data-binary @api_body.json)"
	[[ "$body" == *'"unchanged":true'* ]] || {
		echo "the unchanged save did not report unchanged: $body" >&2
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

# A missing input file must abort with the same error as normal runs.
verify_missing_file() {
	local status=0
	wait "$server_pid" || status=$?
	server_pid=""
	[[ "$status" -eq 1 ]] || {
		echo "the editor exited with status $status on a missing input file, want 1" >&2
		return 1
	}
	grep -q "was not found" server.log || {
		echo "the missing-input-file error does not mention the file" >&2
		return 1
	}
}

if [[ ! -x "$microci_bin" ]]; then
	echo "binary not found: $microci_bin" >&2
	exit 1
fi

printf '%s' "$fixture_source" >"$fixture_name"

if ! start_server -i "$fixture_name"; then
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

# Restart the server against the fixture pipeline file and cover the API v1
# contract, then the Ctrl-C shutdown path.
if ! start_server -i "$fixture_name"; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

if ! verify_api_routes; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

if ! verify_sigint_shutdown; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

# The same missing-file rule as normal runs: error out instead of starting.
rm -f missing.microCI.yml
"$microci_bin" --editor -i missing.microCI.yml >server.log 2>&1 &
server_pid=$!

if ! verify_missing_file; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

echo "[runtime] PASS  $test_name"
