---
title: "Consolidated roadmap: issues triage + quick wins + hardening (ordered easy → hard)"
status: draft
created: "2026-12-29T20:02:16.140Z"
type: feature
---

# Consolidated roadmap — microCI backlog & hardening

**Date:** 2026-12-29 · **Repo state:** v0.61.0, master HEAD `20d594f` · **Open issues:** 64
(after closing #4 and #112 during consolidation)

Supersedes & consolidates (all moved to `.pi/plans/archive/`):
- `2026-12-07-github-issues-triage-md.md` (master triage)
- `2026-12-08-phase3-quick-wins.md` (quick-wins sub-plan)
- `2026-07-23-github-bug-fix-plan.md` (bug triage)
- `2026-07-23-ssh-passphrase-support-plan.md` (#30 detail plan)
- `2026-12-16-ci-hardening-zapfast-imports.md` (CI hardening)

Already done & archived (verified): golang plugin, `--editor` (PR #156) + follow-ups #157/#158,
step-level `if` (PR #159), #160 fetch-via-ssh (plan complete, issue closed), project check
Phase A (runtime 18/0/18), triage Phase 1 (10 issues closed), CI hardening phases 1/2/6 (mostly).

**Re-verified 2026-12-29:** none of the Tier-1 quick wins are implemented yet
(no `--log-level`, `--latest`, `-s/--skip-plugin`, `pdf_engine`, `strict_host_checking`,
`GCC_COLORS`, `docker_mirrors`, `chown` options, curl runtime test; `mTempSkip` still
hardcoded at `MicroCI.cpp:486`; `bitnamilegacy/git:latest` still in 2 parsers).

Ordering: **quick wins → hard**. Effort: S ≈ <1h, M ≈ half day, L ≈ 1+ day.

---

## Tier 1 — Quick wins (S/M, no design decisions needed)

### 1a. Docs & onboarding cluster (all S, one docs pass)
| # | Task | Notes |
|---|------|-------|
| #135 | **Install on cover page — scope ready (issue #135 body)** | Add `## Install` section to `docs/index.md` right after "Execute anywhere": one-liner from `110_install.md` (`curl -fsSL https://microci.dev/install.sh | bash`) + requirements note + **absolute** link `https://microci.dev/110_install/` (generator only rewrites `](images/` + `](160_ai_agent_skill.md)` — relative doc links are dead in the README). Regenerate README.md via the pipeline sed; keep `110_install.md` as single source of truth; `.microCI.yml` read-only. |
| #164 | Warn that first image pull takes time | New issues' example shows `bitnamilegacy/git:latest` → coordinate with #61 wording |
| #162 | Docker install hint per detected OS | Extend preflight message in `sh/MicroCI.sh` (+ docs page) |
| #163 | Alternative known_hosts setup | Docs + possibly relax preflight; SSH area → see dependencies |
| #111/#113 | Reference microci-runner/book | One "related projects" docs page (#112 editor reference closed 2026-12-30 — docs/122 already links microci-editor) |
| #105 | **sent plugin — IMPLEMENTED 2026-12-30, pending commit** | Full plugin (not just docs): `dockerfiles/sent/` image (sent built from source + pdf patch + toggle-cursor patch + `-o` CLI patch, JetBrainsMono Nerd Font Mono default, farbfeld + xlib/xft deps), `SentPluginStepParser.{hpp,cpp}`, `new/sent.yml`, docs `263_plugin_sent.md`, default-image table, snapshot test `test/snapshot_cmd_new/sent/`. Headless PDF via `sent-pdf` wrapper (Xvfb, no display); interactive mode forwards host X11 (`DISPLAY`, `/tmp/.X11-unix`, conditional `XAUTHORITY`), XWayland-only on Wayland. End-to-end validated on real `sent/microci.sent`: 14-page distinct PDF, clang-tidy clean, full test suite green (except pre-existing `asciidoc_01` failure — see note). Docker Hub `:latest` is stale (no `sent-pdf`); CI `docker-image.yml` auto-discovers `dockerfiles/sent/Makefile` and will republish `0.1.0`+`latest` on push. |

### 1b. Small code changes (S/M)
| # | Task | Where |
|---|------|-------|
| #17 | Check `.clang-format` exists before formatting | ClangFormat plugin — verify current behavior first |
| #104 | Redirect gitlab banner to microCI.log | Generated-script UX |
| #166 | More verbose docmd log | `src/DocmdPluginStepParser.cpp` logging |
| #107 | `--log-level` flag + `MICROCI_LOG_LEVEL` env | Gate ConsoleBox debug/info; no spdlog in microCI |
| #58 | `--latest` flag | Print latest GitHub release tag (reuse `releases/latest` call in `sh/MicroCI.sh`) |
| #80 | `GCC_COLORS=always` in Cpp plugin | Inject env, overridable by user envs (decision recorded 2026-12-08) |
| #1 | `plugin.pdf_engine` key | `PandocPluginStepParser.cpp:44`; default xelatex; Beamer unaffected |
| #88 | `ssh.strict_host_checking: false` | `parseSsh` in `PluginStepParser.cpp:393` |
| #115 | `plugin.chown` bool (default true) | Fetch inja templates `FetchPluginStepParser.cpp:104-113` |
| #56 | `plugin.chown_workspace` bool (default false) | Same area as #115 — do together |
| #16 | Runtime test of curl preflight | `test/runtime/` asserting `sh/MicroCI.sh` check |

### 1c. Step-filtering & images (M — do in this order)
| Order | # | Task | Notes |
|-------|---|------|-------|
| 1 | #96 | Pull only used images | Filter the parse loop (`MicroCI.cpp:444-463`), not just main() list (`:486-491`) |
| 2 | #79 | `-s/--skip-plugin a,b` | Replace hardcoded `mTempSkip` (`MicroCI.cpp:486`) with CLI set; SkipPluginStepParser already wired |
| 3 | #97 | Top-level `registry.replace:` map — raw exact whole-name replacement (**scope decided in issue #97 body**; #85 closed as dup) | Apply in `stepDockerImage()` (`PluginStepParser.cpp:93`) **before** `AddDockerImage()` so pull list + generated script get replaced names (incl. global default, `MicroCI.cpp:495-500,634`); no prefix/suffix/patterns, no env vars; after #96 touches same code; docs: dedicated page `docs/114_docker_registry.md` + pointer from `common-fields.md`, `make -C docs` |

**Skipped by user decision (do not implement):** #87 (script readability), #86 (docker login).

## Tier 2 — Bugs (M)
| # | Task | Notes |
|---|------|-------|
| #61 | Replace `bitnamilegacy/git:latest` | Hardcoded in TWO parsers: `FetchPluginStepParser.cpp:47` + `GitPublishPluginStepParser.cpp:67`; update doc 261, docs 212/221, ~12 snapshot/test files; consider centralizing defaults. #164's example depends on this wording |
| #84 | `only:` + `-N <n>` step-selection bug | Add runtime regression test; issue open since 2026-07 |
| #30 | Passphrase-protected SSH keys | See ssh-passphrase sub-plan (archived) for phases + **open questions**: interactive-only? auto-start agent? forward only for SSH steps? Decide then implement ssh-agent based; no ssh-agent code exists yet |

## Tier 3 — Medium features (M/L, one branch/PR each)
| # | Task | Notes |
|---|------|-------|
| #7 | **Doxygen C++/VHDL — scope vision ready (issue #7 body)** | VHDL out of the box: FILE_PATTERNS `*.vhd/*.vhdl`, defaults EXTRACT_ALL/RECURSIVE/UML_LOOK=YES, COLLABORATION_GRAPH=NO, DOT_IMAGE_FORMAT=svg + INTERACTIVE_SVG=YES; consider pinning the doxygen version in `dockerfiles/doxygen`. Wire the parsed-but-unused `html.header/footer/stylesheet` keys (or drop them). Docs: `--!` convention (a plain `--` splits blocks), no multiline comments pre-VHDL-2008, fenced-code workaround for doxygen#8231, limitation doxygen#8450. Add VHDL fixture + snapshot test (no doxygen tests exist today). |
|---|------|-------|
| #8 | **ASN1SCC C+Rust — scope vision ready (issue #8 body)** | Harden `dockerfiles/asn1`: pin upstream release tag (`4.9.281.0`, `esa/asn1scc` — the `maxime-esa` clone is identical content) instead of floating master; fix version mismatch (Makefile 0.2.0 vs README 0.11.0); add gcc + cargo/rustc to the runtime stage (currently generates but cannot compile). New `asn1` plugin (grammar/language/encoding/acn_file/output_dir/type_prefix/compile keys), `new/asn1.yml`, docs page. Adapt curated upstream `v4Tests` cases (e.g. `test-cases/acn/01-INTEGER/001.asn1` + `sample.asn`) into C round-trip (gcc) and Rust round-trip (cargo) snapshot tests. |
| #136 | **Enforce safe ssh keys (NEW)** — scoped in issue body | Rename `ssh.format` → `ssh.key_name` (legacy `format` warns + falls back; precedence `key_name` > `format` > `MICROCI_DEFAULT_SSH_KEY_NAME` > `id_rsa`); embed reference scan script as `sh/ssh_key_scan.sh` → generated-script prologue; scans `$HOME/.ssh` + every `ssh.copy_from`; policy `MICROCI_SSH_KEY_CHECK=warn` (default, block on UNSAFE) `\| strict \| off`; docs `common-fields.md` + snapshots; pairs with #30/#88 |
| #119 | **Binary size: musl vs UPX investigation (NEW, scoped in issue #119 body)** — baseline 12.2 MiB static glibc + stripped; measure glibc / glibc+UPX / musl / musl+UPX + startup + test suite; cheaper flags (`-Os`/`-Oz`/`-flto`) and the #120 OpenSSL drop first; deliverable = report + recommendation |
| #83+#81 | asciidoctor-mathematical + lists | Same docker image, one PR |
| #70 | JFrog plugin options | Pass JFROG_* env vars |
| #74 | CTRF test reports | Emit CTRF JSON alongside junit |
| #23 | hadolint plugin | New plugin (`hadolint/hadolint`) |
| #63 | Rust plugin | New parser + cargo image |
| #60 | shfmt formatting | Format generated scripts / lint |
| #24 | Secret token protection | `bash +o history`/xtrace control around credential steps |
| #22 | clang-include-fixer | Low priority |
| #66 | docker scout | CI job scanning published images |
| #122+#6 | GitLab workflow integration | Issue has SSH-key + pipeline example; #6 = default config file |
| #71 | **Confluence upload (NEW, uncovered)** | Needs investigation: API/auth model first — likely L |
| #103 | **Windows scoop update path (NEW, scoped in issue #103 body)** — bucket repo `geraldolsribeiro/scoop-microci` manifest pinned at 0.51.1 vs release 0.61.0; bucket repo has no workflows; add release-triggered workflow (`release: [published]` + prerelease guard + `workflow_dispatch` backfill; hash the zip itself — the release's `microCI.sha256` covers the Linux binary only) writing `bucket/microci.json` via contents API with a `SCOOP_BUCKET_TOKEN` secret; add `## Install on Windows` to `docs/110_install.md` (scoop + manual zip), `make -C docs` |

## Tier 4 — CI hardening remainder (from archived zapfast plan)
| Phase | Task | Status |
|-------|------|--------|
| 3 | `.github/ISSUE_TEMPLATE/` (bug.yml, feature.yml, config.yml) + `PULL_REQUEST_TEMPLATE.md` | **Not done** — templates capture `microCI -v`, OS, pipeline file, `.microCI.log` |
| 4 | Workflow-level `permissions: contents: read` on `c-cpp.yml`, `docker-image.yml`, `publish-documentation.yml` (+ `policy.yml` etc. already have it) | **Partial** — timeouts done; permissions missing on the 3 main workflows; keep per-job escalations |
| 5 | Gate `windows` job (`if: push \|\| contains(...labels, 'full-ci')`) | **Not done** |
| 6 | Curated per-tag release notes from Changelog.md (draft release + `latest` notes already work) | **Verify leftover**; optional attestations/IndexNow |

Working agreements (from archived plan): one commit per item; `yaml.safe_load` validation;
touch only `.github/**`; branch + PR; ask before merging; Changelog under `[Unreleased]`.

## Tier 5 — Docs batch (M, one pass)
#130 (translate remaining Portuguese texts repo-wide — scoped in issue body: `sh/NotifyDiscord.sh` strings, `docs/intmain_docmd.pu`, `test/.microCI.yml`+`default.sh` pair; keep `MicroCIUtils.cpp` accent map), #125 (document YAML block-scalar/multiline usage — scoped in issue body: block scalars already verified working end-to-end; add "Multi-line values" subsection to `docs/snippets/common-fields.md` anchored on step `description` (folded `>`) + `bash`/`sh` (literal `|`); `make -C docs`), #78 (plantuml best practices), #57 (volumes usage page),
#39 (unattended update crontab). #82 (deepwiki sync) → **discard/close**.

## Tier 6 — Investigate / clarify (⏸️ need user/reporter input before acting)
| # | Question |
|---|----------|
| #137 | **TinyGo (clarified, issue #137 body)** — not a priority; **key-only path works today** (`golang` plugin + `docker: tinygo/tinygo:0.45.0`, official image; `devices:` passthrough for flashing). New plugin/`dockerfiles/tinygo` image only if demand; cheap docs-only action available (TinyGo note in `docs/plugins/260_plugin_golang.md`). Investigation checklist in issue body. RP2040/RP2350: `tinygo-org/pio` (piolib drivers, committed generated code; pioasm only for new `.pio` programs) + extension point — extend `dockerfiles/raspberry_pico` with pinned TinyGo + pioasm built from its existing pico-sdk clone (no plugin code change). |
| #116 | **Podman viability (NEW, uncovered)** — research spike |
| #133 | Encrypted env file: age vs sops vs git-crypt? scope? |
| #118 | Lua config: is `src/lua.md` (untracked) the direction? keep or delete? |
| #114 | cpp-httplib external: `include/3rd/httplib.h` now vendored+pinned (need met), but the literal `external/*.yml` ask was explicitly scoped out of the editor feature — close or keep? |
| #120 | Remove OpenSSL (`-lcrypto`): audit already recorded in issue body — single MD5 use (`src/main.cpp:998–1006`, pwdRepoId); companion to the #119 size investigation (Tier 3) |
| #62 | Garage plugin: MinIO variant or separate? |
| #67 | RFC diagrams: tool choice undecided |
| #75 | Copy-all-repo-files use case unclear |
| #90 | Docker image cache management: scope unclear |
| #14 | Fetch dependency diagram: which types/when? |
| #132 | awesome-hpp libs: which ones, for what? |

## Dependencies map
- **SSH area (sequence):** #88 (quick flag) → #163 (docs) → #136 (key scan) → #30 (passphrase, needs decisions).
- **#61 before/with #164** wording (bitnami example); #61 touches doc 261 + snapshots.
- **#96 → #79 → #97**: same code region (`MicroCI.cpp` parse loop, `stepDockerImage`); #85 closed as dup of #97.
- **#115+#56** together (same fetch templates); pairs with closed uid/gid work.
- **#137** moved to Tier 6 — key-only via golang plugin `docker:` override; no new plugin needed for now.
- **#135**: edit `docs/index.md` + regenerate README (never hand-edit README); use absolute URLs for new cover links.
- **.microCI.yml is read-only** for agents (repo rule); CI plans touch `.github/**` only.

## Conventions for every task
- `make -C src` (+ `make -C src tidy` when practical) and `make -C test` before committing;
  `make -C test update` only after verifying snapshot diffs.
- Docs: edit `docs/plugins/NNN_*.md` → `make -C docs` (never `help/*.txt` by hand).
- Close each GitHub issue with the implementing commit/flag; keep Changelog `[Unreleased]` current.
- One commit per item; short imperative capitalized messages; ask before committing/merging.
