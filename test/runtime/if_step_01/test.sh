#!/usr/bin/env bash
set -euo pipefail

# Per-test runtime wrapper for the step-level 'if' guard property.
#
# Flow:
# - generate the pipeline and run it with bash (unsafe plugin, host commands)
# - verify which steps ran (marker file) and which were skipped (output)
# - verify that an invalid 'if' expression fails fast with an error box
#
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$script_dir"
test_name="$(basename "$script_dir")"

run_pipeline() {
	rm -f .if_step_marker run.log
	../../../bin/microCI 2>&1 | bash >run.log 2>&1
}

verify_runtime() {
	# Steps a, d, e, f, g and h must have run; steps b and c must have skipped.
	if ! diff --color --unified marker.ref .if_step_marker; then
		return 1
	fi

	local skip_count
	skip_count=$(grep -c "if condition not met" run.log || true)
	if [[ "$skip_count" -ne 2 ]]; then
		echo "[runtime] FAIL  $test_name: expected 2 skipped steps, got $skip_count" >&2
		return 1
	fi
}

verify_invalid_if() {
	rm -f .if_step_marker run_invalid.log

	local rc=0
	../../../bin/microCI -i invalid_microci.yml >run_invalid.log 2>&1 || rc=$?
	if [[ "$rc" -eq 0 ]]; then
		echo "[runtime] FAIL  $test_name: invalid 'if' expression did not fail" >&2
		return 1
	fi

	if ! grep -q "unknown context 'github.ref'" run_invalid.log; then
		echo "[runtime] FAIL  $test_name: missing explanatory error box" >&2
		return 1
	fi

	if [[ -f .if_step_marker ]]; then
		echo "[runtime] FAIL  $test_name: invalid pipeline must not run any step" >&2
		return 1
	fi
}

verify_listing() {
	# The statically disabled step must be shown as [SKIP] by `microCI -l`.
	local list_output
	list_output=$(../../../bin/microCI -l 2>&1) || return 1

	if ! grep -q "\[SKIP\].*Step B static false" <<<"$list_output"; then
		echo "[runtime] FAIL  $test_name: 'microCI -l' must tag the static false step as [SKIP]" >&2
		return 1
	fi

	if grep -q "\[SKIP\].*Step A runs without if" <<<"$list_output"; then
		echo "[runtime] FAIL  $test_name: step without 'if' must not be tagged as [SKIP]" >&2
		return 1
	fi
}

if ! run_pipeline; then
	echo "[runtime] FAIL  $test_name"
	cat run.log
	exit 1
fi

if ! verify_runtime; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

if ! verify_listing; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

if ! verify_invalid_if; then
	echo "[runtime] FAIL  $test_name"
	exit 1
fi

rm -f run.log run_invalid.log

echo "[runtime] PASS  $test_name"
