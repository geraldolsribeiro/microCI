#!/usr/bin/env bash
"$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)/runner_helper.sh" number_overrides_only snapshot_create_script/number_overrides_only/input.yml snapshot_create_script/number_overrides_only/expected.sh -N 1
