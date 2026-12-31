#!/usr/bin/env bash
# Objective (#16): the generated pipeline checks that curl is installed before
# running anything, and stops with a clear error when it is missing.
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

# Minimal pipeline: the steps themselves must never run; the test only
# exercises the dependency preflight checks of the generated script.
cat >.microCI.yml <<'YAML'
steps:
  - name: "Never reached"
    docker: "debian:stable-slim"
    plugin:
      name: bash
      bash: |
        echo 'MICROCI_CURL_PREFLIGHT_MARKER'
YAML

# Generate the script (generation itself does not need curl).
"$microci" >build.sh 2>gen_err.txt || fail "microCI failed to generate the script"

# PATH with the tools needed before the curl check (tr, tee, uname, jq, yq)
# but without curl, docker or ssh-keygen.
tmpbin="$(mktemp -d)"
for tool in tr tee uname jq yq; do
  ln -s "$(command -v "$tool")" "$tmpbin/$tool" || fail "cannot link $tool for the restricted PATH"
done

# Run the generated script with the restricted PATH: it must stop at the curl
# check with the "curl was not found" error and never reach the pipeline.
if PATH="$tmpbin" /bin/bash build.sh >out.txt 2>&1; then
  fail "the script succeeded but curl is not in PATH"
fi
grep -q "The utility curl was not found in the system" out.txt ||
  fail "missing the curl-not-found error message"
grep -q "sudo apt install curl" out.txt ||
  fail "missing the apt install hint for curl"
if grep -q "MICROCI_CURL_PREFLIGHT_MARKER" out.txt; then
  fail "pipeline steps ran even though curl is missing"
fi
if grep -q "The utility ssh-keygen was not found" out.txt; then
  fail "the ssh-keygen check ran before the curl check"
fi

rm -rf "$tmpbin"
echo "PASS: curl_preflight_01"