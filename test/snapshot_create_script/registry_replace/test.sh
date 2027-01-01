#!/usr/bin/env bash
"$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)/runner_helper.sh" registry_replace snapshot_create_script/registry_replace/input.yml snapshot_create_script/registry_replace/expected.sh
