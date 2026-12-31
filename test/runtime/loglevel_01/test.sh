#!/usr/bin/env bash
# Objective (#107): the ConsoleBox debug/info output is gated by a log level.
# The default level is 'info': informational boxes (e.g. the one printed when
# '.microCI.yml' is created from the template) are hidden, and '--log-level
# debug' (or MICROCI_LOG_LEVEL=debug) makes them visible again. An unknown
# level is rejected with an error.
set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
microci="$script_dir/../../../bin/microCI"

workdir="$(mktemp -d)"
trap 'rm -rf "$workdir"' EXIT
cd "$workdir"

fail() {
  echo "FAIL: $1"
  exit 1
}

# 1. Default level (info): the template-creation box is debug output and must
#    be hidden.
"$microci" -n bash >out_default.txt 2>&1 || fail "microCI -n bash failed at the default log level"
grep -q "created from the template" out_default.txt && fail "debug box was shown at the default log level"

# 2. --log-level debug: the box becomes visible.
rm -f .microCI.yml
"$microci" --log-level debug -n bash >out_debug.txt 2>&1 || fail "microCI --log-level debug -n bash failed"
grep -q "created from the template" out_debug.txt || fail "debug box was not shown with --log-level debug"

# 3. MICROCI_LOG_LEVEL=debug: same, via the environment variable.
rm -f .microCI.yml
MICROCI_LOG_LEVEL=debug "$microci" -n bash >out_env.txt 2>&1 || fail "MICROCI_LOG_LEVEL=debug microCI -n bash failed"
grep -q "created from the template" out_env.txt || fail "debug box was not shown with MICROCI_LOG_LEVEL=debug"

# 4. Unknown levels are rejected.
rm -f .microCI.yml
"$microci" --log-level bogus -n bash >out_invalid.txt 2>&1 && fail "invalid log level was accepted"
grep -q "Invalid log level" out_invalid.txt || fail "missing error message for the invalid log level"

echo "PASS: loglevel_01"