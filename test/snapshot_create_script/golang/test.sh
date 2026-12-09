#!/usr/bin/env bash
"$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)/runner_helper.sh" golang snapshot_create_script/golang/input.yml snapshot_create_script/golang/expected.sh
