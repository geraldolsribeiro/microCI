---
title: "Sub-pipeline orchestration via top-level `subpipelines:` key"
status: draft
created: "2027-01-02T15:03:13.070Z"
updated: "2027-01-02T18:13:03.376Z"
type: feature
---

# Sub-pipeline orchestration

## Goal
Add a top-level `subpipelines:` key to `.microCI.yml`. When present, `microCI | bash`
(no new CLI flag) generates an orchestrator script that enters each sub-directory with
`pushd`, runs `microCI <params> | bash` there (binary resolved from **PATH**), then
`popd` back. If any sub-pipeline exits non-zero, the parent fails.

```yaml
subpipelines:
  - dir: some/folder
    params: -O my_only_step
  - dir: another/folder
```

## Decisions (locked)
- **Not a plugin.** Top-level key, handled in the generator — no `*PluginStepParser`.
- `subpipelines:` and `steps:` are **mutually exclusive** (hard error if both).
- Trigger is the presence of `subpipelines:`; plain `microCI | bash`. No new CLI param.
- Runtime mechanics: `pushd <dir>` → `microCI <params> | bash` → `popd`.
- Sub-pipeline binary = `microCI` from **PATH** (must be installed in the exec env).
- Parent **fails** on first non-zero sub-pipeline (fail-fast).
- Sequential execution, in YAML order.
- `dir` is required; `params` is an optional verbatim CLI-arg fragment.
- Reuse the **full** `initBash()` template (banner, `MICROCI_PWD`, logging, helpers) and
  emit a custom `main()`; template has `pipefail` but **no `set -e`**, so `$?` is captured
  and `popd` always runs before the parent exits.
- **Custom echo lines** announce entering/leaving each sub-pipeline.
- **Log aggregation:** after each sub-pipeline, append its `<dir>/.microCI.log` to the
  top-level `.microCI.log` (with a separator header), even when the child fails.
- **Nesting is allowed:** a sub-pipeline's own `.microCI.yml` may itself declare
  `subpipelines:` — each level runs a full `microCI` (from PATH) that handles it recursively.
- **Validate at generation:** each `dir` must exist and contain a `.microCI.yml` (fail-fast).
- **Core-only:** no `microCI --new subpipelines` scaffold, no `new/subpipelines.yml` example.

## Generated script shape (per entry)
```bash
  # ---- Sub-pipeline: some/folder ----
  echo ">>> Entering sub-pipeline 'some/folder'"
  pushd "some/folder" > /dev/null || { echo "ERROR: cannot enter directory 'some/folder'" >&2; exit 1; }
  microCI -O my_only_step | bash
  MICROCI_SUBPIPELINE_EXIT=$?
  popd > /dev/null || exit 1
  if [ -f "some/folder/.microCI.log" ]; then
    { echo ""; echo "========== Sub-pipeline log: some/folder =========="; cat "some/folder/.microCI.log"; } >> .microCI.log
  fi
  if [ "${MICROCI_SUBPIPELINE_EXIT}" -ne 0 ]; then
    echo "ERROR: sub-pipeline 'some/folder' failed with exit code ${MICROCI_SUBPIPELINE_EXIT}" >&2
    date >> .microCI.log
    exit "${MICROCI_SUBPIPELINE_EXIT}"
  fi
```
(no `params` → `microCI | bash`). Wrapped in `function main() { date >> .microCI.log; ...; date >> .microCI.log }`
followed by `main` and the standard usage footer.

---

## Phase 1 — C++ generator (`src/MicroCI.cpp`, `include/MicroCI.hpp`) — ✅ DONE
- [x] Declared `void buildSubpipelinesScript(const YAML::Node &CI);` in `include/MicroCI.hpp`.
- [x] `ReadConfig()` branches on `CI["subpipelines"]` right after `initBash(CI)`; mutual-exclusion
      error when `steps` also present; else `buildSubpipelinesScript(CI); return mIsValid;`.
- [x] Implemented `buildSubpipelinesScript()` (src/MicroCI.cpp ~L765): validates sequence/non-empty,
      per-entry non-empty scalar `dir` + optional single-line `params`, and `std::filesystem`
      existence/dir/`.microCI.yml` checks, all via `errorConsoleBox` + `invalidConfigurationDetected()`.
- [x] No new `.cpp`; `src/single_compilation_unit.cpp` regenerates automatically.

## Phase 2 — Build & smoke verification — ✅ DONE
- [x] `make -C src` succeeds (only pre-existing static-link dlopen warnings). `bin/microCI` rebuilt.
- [x] Smoke: generation exit 0, `bash -n` SYNTAX OK, generated `main()` matches the locked design.
- [x] Smoke: 5 error paths (mutual exclusion, missing dir, dir w/o `.microCI.yml`, scalar
      `subpipelines`, entry missing `dir`) all exit 1 with correct boxes; output channel and
      `exit=1` identical to the pre-existing malformed-YAML path.
- [x] Runtime (stub `microCI` on PATH): pushd/popd, entry/exit echo lines, log aggregation
      (incl. failed child), failure propagation (parent exit=child code), and **fail-fast**
      (3rd child never ran) all verified.
- [x] Runtime (real Docker, `debian:stable-slim` local): **nested** parent→child→grandchild
      executes; recursion, per-level log aggregation, and output bubbling to the top log verified.

## Phase 3 — Tests — ✅ DONE
- [x] Snapshot case `test/snapshot_create_script/subpipelines/`: `input.yml` (entries `child_a`,
      `child_b` with `params: -O only_step`, and `nested`), fixture sub-dirs `child_a/`, `child_b/`,
      and a **nested** `nested/` (own `subpipelines:` → `grandchild/`), `expected.sh`, and a
      self-contained `test.sh` (isolated workspace incl. sub-dirs, since `runner_helper.sh`
      isolates only `input.yml`).
- [x] `snapshot_create_script` suite: **pass=33 fail=0 skip=1** (new `subpipelines` PASS).
      `snapshot_cmd_new` pass=26, `snapshot_cmd_external` pass=8 — no regressions.
- [x] `update_expected.sh` verified idempotent for the new fixture (safe under `make -C test update`).
- [ ] (Optional) Runtime case `test/runtime/subpipelines_01/` — deferred; recursion already proven
      by the real-Docker nested smoke test. Revisit if a committed integration test is desired.

## Phase 4 — Docs & example — ✅ DONE
- [x] New feature page `docs/115_subpipelines.md` (next free number; core feature, **not**
      `docs/plugins/`): the key, mutual exclusion with `steps:`, `dir`/`params` properties,
      pushd/popd runtime semantics, PATH-resolved binary, fail-fast sequential execution,
      log aggregation (with the `========== Sub-pipeline log: <dir> ==========` header),
      nesting/recursion, generation-time validation, example, and limitations.
- [x] MkDocs nav: `mkdocs.yml` lives at the **repo root** (not `docs/`) and has **no explicit
      `nav:`** — Material auto-generates nav from the numbered filenames, so `115_*.md` slots
      in between `114_docker_registry.md` and `120_help.md` with no nav edit.
- [x] Warning/note rendered with the repo's `> **Warning:**` blockquote convention (only the
      classic `admonition` extension is enabled; `> [!warning]` is not). Verified the
      "step-filtering flags are inert" claim against the code: the `subpipelines:` branch
      returns at `src/MicroCI.cpp:483`, before the `mOnlyStep`/`mOnlyStepNumbers` filtering
      at L498+.
- [x] (Core-only — **no** `--new subpipelines` scaffold and **no** `new/subpipelines.yml`.)
- Note: `mkdocs` is not installed locally, so the site build could not be run; the page is
  plain Markdown + a table + a blockquote, matching the style of `114_docker_registry.md`.

## Phase 5 — Verification & ship — ✅ DONE
- [x] `make -C src` — up to date (binary already rebuilt in Phase 1/2; `bin/microCI` current).
- [x] `make -C test` — **all suites green, zero failures**:
      `snapshot_create_script` pass=33 fail=0 skip=1 (new `subpipelines` PASS),
      `snapshot_cmd_new` pass=26 fail=0 skip=1, `snapshot_cmd_external` pass=8 fail=0 skip=0,
      `runtime` pass=30 fail=0 skip=18 (Docker available; skips are pre-existing/opt-in).
- [x] clang-tidy: ran the **default** check set (what `make -C src tidy` uses) on the changed
      translation unit `src/MicroCI.cpp` with the project's `CXXFLAGS` → **exit 0, no
      diagnostics**. Confirmed the tooling fires (a `clang-analyzer-unix.Malloc` probe is
      caught), so the clean result is meaningful. The full `make -C src tidy` was not run
      end-to-end because `single_compilation_unit.cpp` concatenates every source (very slow);
      the changed code is verified clean.
- [x] Committed on `feature/subpipelines-orchestration` as `2b60276` — "Add sub-pipeline
      orchestration via top-level subpipelines key" (11 files, +1023). Pre-existing WIP
      (`include/ConsoleBox.hpp`, `src/ConsoleBox.cpp`, `.pi/plans/2026-12-29-consolidated-roadmap.md`,
      `sh/ssh_key_scan.sh`, `src/lua.md`) deliberately left **out**; the pure-timing JUnit diff
      (`test/snapshot_cmd_external/snapshot-cmd-external-junit.xml`) was discarded. `bin/microCI`
      is gitignored (`.gitignore:4`, never committed) so it is not part of the change.
- [x] Pushed the branch to `origin` (upstream set) and opened **PR #183** against `master`:
      https://github.com/geraldolsribeiro/microCI/pull/183 — verified OPEN, base `master`,
      head `feature/subpipelines-orchestration`, single commit, exactly the 11 feature files.
- [x] User confirmed before committing (per repo convention).

## Out of scope / notes
- No per-entry "continue on error" (parent always fails fast).
- Nested sub-pipelines are **supported** (each level runs a full `microCI` from PATH).
  Cyclic `subpipelines:` references would loop and are not guarded (user's responsibility).
- Step-filtering flags (`-N/-O/-x/-s`) have no steps to filter in orchestrator mode; they
  are inert. `-T/--test-config` still validates the config.