#!/usr/bin/env bash
set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"

source ../../test_helpers.sh

# Objective (#104): step stdout and stderr are both captured in .microCI.log,
# so noise emitted on stderr (e.g. SSH server banners during git fetch) does
# not pollute the step status line on the terminal.

# Capture what the terminal sees (banner, step title line, OK/FAILED).
# The step body redirects its own stderr into .microCI.log, so the runner
# capture must not contain the step's stderr output.
run_microci() {
  "$script_dir/../runner_helper.sh" "$test_name" '../../../bin/microCI | bash' >terminal_output.txt 2>&1
}

verify_runtime_output() {
  # Both streams must land in the log...
  grep -q 'MICROCI_STDOUT_MARKER_05' .microCI.log
  grep -q 'MICROCI_STDERR_MARKER_05' .microCI.log

  # ...and the stderr output must not leak to the terminal step status.
  if grep -q 'MICROCI_STDERR_MARKER_05' terminal_output.txt; then
    echo "stderr marker leaked to the terminal output" >&2
    return 1
  fi
}

run_test_expect_success