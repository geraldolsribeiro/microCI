#!/usr/bin/env bash
"$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)/runner_helper.sh" nodejs snapshot_create_script/nodejs/input.yml snapshot_create_script/nodejs/expected.sh
