---
title: "microCI project check — findings & fix options"
status: draft
created: "2026-12-07T17:56:01.874Z"
updated: 2026 Dec 07 - 23:15:30
type: chore
---

# microCI project check — findings & fix options

Date: 2026-12-07 · Version: 0.53.0 → 0.53.1 (post-fix rebuild) · Branch: master

## Summary of checks

| Check                                                  | Result                                                                  |
|--------------------------------------------------------|-------------------------------------------------------------------------|
| Build `make -C src` (-Wall -Wextra -Wpedantic -Werror) | ✅ PASS (benign static-link glibc notes)                                |
| snapshot_create_script                                 | ✅ 23 pass / 0 fail / 1 skip                                            |
| snapshot_cmd_new                                       | ✅ 21 pass / 0 fail / 1 skip                                            |
| snapshot_cmd_external                                  | ✅ 8 pass / 0 fail                                                      |
| runtime tests (before)                                 | ⚠️ 13 pass / 5 fail / 18 skip                                           |
| runtime tests (after Phase A)                          | ✅ **18 pass / 0 fail / 18 skip**                                       |
| cpp-validator (static analysis)                        | ⚠️ warnings only (98 "errors" = false positives, missing include paths) |

## Findings

### F1. Runtime test failures (5) — ALL FIXED

| Test                | Root cause found                                                                                                                                                                                   | Fix applied                                                                                                                                                                              |
|---------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `unsafe_01`         | Snapshot expected hostname `chronos.local`; machine is `athena`                                                                                                                                    | A1: fixture pipes `hostname`/`whoami` through `sed` placeholders; ref updated → PASS                                                                                                     |
| `asciidoc_01`       | **Not whitespace**: inja error `variable 'UID' not found` — `AsciidocPluginStepParser::Parse` (and Pandoc) never call `parseRunAs()` but render `--user {{UID}}:{{GID}}` (regression from e920c3a) | A2: added `data = parseRunAs(step, data, "root");` in both parsers; PASS                                                                                                                 |
| `bash_04`           | `dpkg -l` column whitespace differs from recorded ref                                                                                                                                              | A2: diff now normalizes with `tr -s ' '` on both sides → PASS                                                                                                                            |
| `cpp_01`            | Fixture hardcoded `clang++-22`/`clang-22`; image ships `clang` 23.1 only; ref baked in `GCC 14.2`/`Clang 22.1`                                                                                     | A3: bash fallback chain `clang++-22 → clang++ → clang -x c++ -lstdc++` (no `$`-vars: harness expands them on the host); test.sh normalizes compiler versions to `X.Y` before diff → PASS |
| `raspberry_pico_01` | Image shipped picotool 2.2.0; pico-sdk requires 2.3.0. SDK's `PICOTOOL_FORCE_FETCH_FROM_GIT` env guard is dead code (`if(ENV{...})` always evaluates false in CMake)                               | A4: bumped Dockerfile picotool 2.2.0-a4 → 2.3.1 (release v2.3.1-0), Makefile VERSION 0.2.0 → 0.2.1, rebuilt `intmain/microci_raspberry_pico:latest` locally → PASS                       |

### F2. cpp-validator false positives (OPEN)
- Validator ran without `-I../include -I../include/3rd` → 98 bogus errors. Real build with `-Werror` is clean.
- Fix options: `compile_commands.json` generation (B1), install cppcheck (B2). Not selected.

### F3. Style / modernization warnings (informational) — Phase C SKIPPED by user decision

### F4. Repo hygiene (OPEN)
- ~25 untracked files incl. `install.sh`, `microCI.lua`, `manim/`, `.git.sandbox.tgz` (42 MB). Not selected.
- New untracked artifacts after Phase A work: rebuilt images tags `intmain/microci_raspberry_pico:0.2.1`, test outputs in fixture dirs (`output.txt`, `file.txt`, `.microCI.log`, compiled binaries).

## Fix phases

### Phase A: Test robustness (F1) — ✅ COMPLETE
- [x] A1: `unsafe_01` — hostname/whoami normalized to placeholders
- [x] A2: `asciidoc_01` + `bash_04` — root cause was missing `parseRunAs` in Asciidoc/Pandoc parsers (fixed in src) + `tr -s ' '` diff normalization in bash_04
- [x] A3: `cpp_01` — clang fallback chain + version-normalized diff
- [x] A4: `raspberry_pico_01` — picotool 2.3.1 in rebuilt Docker image (dockerfiles/raspberry_pico)
- Phase C (code modernization): **skipped by user decision**

### Phase B: Tooling (F2) — not selected
- [ ] B1: generate `compile_commands.json` in src/Makefile (bear or compdb)
- [ ] B2: install cppcheck (system change)

### Phase C: Code modernization (F3) — SKIPPED (user decision)

### Phase D: Repo hygiene (F4) — not selected
- [ ] D1: sort untracked files (commit / ignore / remove)

## Verification (done 2026-12-07)
- ✅ `make -C src` clean with `-Werror`
- ✅ `make -C test [test](test)`: create_script 23/0/1 · cmd_new 21/0/1 · cmd_external 8/0/0 · **runtime 18/0/18**
- Files changed: `src/AsciidocPluginStepParser.cpp`, `src/PandocPluginStepParser.cpp`, `test/runtime/{bash_04,cpp_01,unsafe_01}/…`, `dockerfiles/raspberry_pico/{Dockerfile,Makefile}`
