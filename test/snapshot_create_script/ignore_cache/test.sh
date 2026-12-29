#!/usr/bin/env bash
"$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)/runner_helper.sh" ignore_cache snapshot_create_script/ignore_cache/input.yml snapshot_create_script/ignore_cache/expected.sh --ignore-cache
