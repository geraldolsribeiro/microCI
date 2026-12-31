#!/usr/bin/env bash
"$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)/runner_helper.sh" only_step_image snapshot_create_script/only_step_image/input.yml snapshot_create_script/only_step_image/expected.sh
