---
title: "Add Golang development plugin to microCI"
status: draft
created: "2026-12-08T19:06:27.318Z"
updated: "2026-12-08T19:35:31.606Z"
type: feature
---

---
title: "Add Golang development plugin to microCI"
status: done
created: "2026-12-08T19:06:27.318Z"
type: feature
---

# Add Golang development plugin to microCI

## Goal

Add a `golang` step plugin (Docker-based, default image `golang:latest`), modeled end-to-end on the `cpp` plugin: parser, template, doc page, generated help, tests, and README/docs/skills wiring.

## Result

All phases completed and verified:

- Phase 1: `include/GolangPluginStepParser.hpp` + `src/GolangPluginStepParser.cpp`, registered in `src/main.cpp` (`--new`, `--help`, plugin dispatch).
- Phase 2: `new/golang.yml`, `docs/260_plugin_golang.md`, `help/golang.txt` (via `make -C docs`), `docs/120_help.md` regenerated.
- Phase 3: `test/snapshot_cmd_new/golang/` + `test/snapshot_create_script/golang/`; help-list baselines regenerated (`test/help.txt`, `test/snapshot_cmd_new/empty/help.txt`). Suites: cmd_new 22 pass/0 fail, create_script 24 pass/0 fail (golang PASS in both), external 8 pass.
- Phase 4: README.md, docs/index.md, skills/microci-pipeline/SKILL.md, skills/microci-docs/references/plugin-template.md updated.

## Verification

- `make -C src clean && make -C src` — OK (dev build, no UPX; new `USE_UPX=1` production flag added separately).
- `bin/microCI --new golang` and `bin/microCI --help golang` — OK.
- Full `make -C test` — all suites pass except pre-existing, unrelated `raspberry_pico_01` runtime failure (pico-sdk image has picotool 2.2.0, requires 2.3.0).
- clang-tidy (`make -C src tidy`): not runnable in this repo — no `.clang-tidy` config present, clang-tidy 22 errors with "no checks enabled" for any source (pre-existing, unrelated to golang).