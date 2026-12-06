#!/usr/bin/env bash
set -euo pipefail

# Regenerate `microCI --new <plugin>` fixtures in canonical YAML form.
# This helper mirrors snapshot_create_script/update_expected.yml.
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

rm -f ./mkdocs_material/mkdocs.yml
rm -f ./mkdocs_material/docs/index.md
rm -f ./clang-format/.clang-format

for dir in "$script_dir"/*/; do
  [[ -f "${dir}test.sh" ]] || continue
  test_name="$(basename "$dir")"

  if [ "${test_name}" = "empty" ]; then
    pushd "${dir}" >/dev/null
    ../../../bin/microCI --new >help.txt
    popd >/dev/null
    continue
  fi

  pushd "${dir}" >/dev/null
  rm -f .microCI.yml
  rm -f expected.yml
  ../../../bin/microCI --new "${test_name}"
  mv .microCI.yml expected.yml
  popd >/dev/null

  # if [[ -f "${dir}expected.yml" ]]; then
  #   if output="$("${dir}test.sh" 2>&1)"; then
  #     if grep -q '\[cmd new\] SKIP' <<<"$output"; then
  #       echo "[cmd new] SKIP  $test_name"
  #     else
  #       # The run.sh already validates the fixture; on update we just reuse it.
  #       echo "[cmd new] UPDATED  $test_name"
  #     fi
  #   else
  #     echo "[cmd new] FAIL  $test_name"
  #     printf '%s\n' "$output"
  #     exit 1
  #   fi
  # fi
done
