---
title: "2026-12-08-phase3-quick-wins"
status: in_progress
created: "2026-12-07T20:50:46.868Z"
updated: "2026-12-07T20:50:46.868Z"
type: feature
---

# Phase 3 — Quick wins (evidence-based implementation plan)

Sub-plan of `2026-12-07-github-issues-triage-md.md` → Phase 3.
Every item verified against the code (2026-12-08). **Decisions (2026-12-08): skip #87,
skip #86, #80 = inject GCC_COLORS, #85/#97 = full-name map.**

Status: **in_progress**

---

## Scope after decisions

| Issue | Action | Batch |
|-------|--------|-------|
| #107 log level | `--log-level` flag + `MICROCI_LOG_LEVEL` env gating ConsoleBox | A |
| #58 latest version | `--latest` flag printing latest GitHub release tag | A |
| #79 skip plugins | finish scaffolding at MicroCI.cpp:455; `-s/--skip-plugin a,b` | A |
| #96 pull only used images | skip parsePluginStep for `-N`-excluded steps | A |
| #1 pdf engine | `plugin.pdf_engine` key, default xelatex | B |
| #88 strict host checking | `ssh.strict_host_checking: false` option | B |
| #80 gcc colors | Cpp plugin injects `GCC_COLORS=always` (+override by user envs) | B |
| #115 chown optional | `plugin.chown` bool, default true | C |
| #56 chown whole path | `plugin.chown_workspace` bool, default false | C |
| #85/#97 image rewrite | global `docker_mirrors:` full-name map | C |
| #16 curl test | runtime test of sh/MicroCI.sh preflight | D |
| ~~#87~~ | **skipped per user** | — |
| ~~#86~~ | **skipped per user** | — |

## Implementation notes (from code inspection)

- `stepDockerImage()` at `src/PluginStepParser.cpp:93` → apply docker_mirrors there + in
  pull-loop names so mirror mapping is centralized.
- #96: `-N` currently filters only the `main()` call list (`MicroCI.cpp:486-491`), not the
  parse loop (`:444-463`) → unused images get pulled. Fix = filter the parse loop too.
- #79: replace hardcoded `mTempSkip` (`MicroCI.cpp:455-459`) with `mSkipPlugins` set from
  CLI `-s/--skip-plugin` (comma-separated); matched steps parsed via SkipPluginStepParser.
- #107: no spdlog in microCI; gate `debugConsoleBox`/`infoConsoleBox` in ConsoleBox.cpp via
  a global level; default keeps current visibility.
- #58: reuse the API call already in sh/MicroCI.sh:181 (`releases/latest` + tag_name).
- #1: PandocPluginStepParser.cpp:44 — `plugin.pdf_engine` overrides `--pdf-engine=`;
  Beamer unaffected (verified no hardcoded engine).
- #88: parseSsh hardcodes `-o UserKnownHostsFile=/.microCI_ssh/known_hosts`
  (PluginStepParser.cpp:377).
- #115/#56: chown lines are inside inja templates in FetchPluginStepParser.cpp:104-113.

## Verification

- `make -C src -j"$(nproc)"` clean, then snapshot + runtime suites green per batch.
- Spot checks: `microCI --latest`, `microCI -N 1 | grep 'docker pull'`,
  `MICROCI_LOG_LEVEL=error microCI -l`, skip-plugin run, pdf_engine render, ssh option
  render, mirrors rewrite in generated script.
- Close each issue on GitHub with the implementing flag/commit once done.