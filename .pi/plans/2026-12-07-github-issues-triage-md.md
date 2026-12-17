---
title: "GitHub issues triage: fix/implement/close/discard per issue (70 open)"
status: in_progress
created: "2026-12-07T20:27:34.824Z"
updated: "2026-12-07T20:31:47.059Z"
type: feature
---

# GitHub issues triage — 70 open issues (2026-12-08)

Triage of all open issues in `geraldolsribeiro/microCI` grouped by label, each with a
proposed action: **close** (already implemented), **implement**, **fix**, **docs**,
**investigate**, or **clarify** (unclear intent — batched at the end).

Supersedes `2026-07-23-github-bug-fix-plan.md` (archive it once #61/#30 are handled here).

---

## ✅ Phase 1 result — CLOSED (10, done 2026-12-08)

Closed with evidence comments on GitHub:
**#55** (mermaid), **#26** (VHDL format), **#25** (GHDL image), **#52** (clang-format config),
**#51** (clang-tidy config, auto-loads `.clang-tidy`), **#21** (clang-tidy custom checks),
**#54** (ed25519, commit 34b570e), **#110** (uid/gid via parseRunAs),
**#65** (HOME env, commit edaf3fc), **#76** (doxygen image tracks alpine:latest).

Moved OUT of the close list during verification:
- **#7 doxygen C++ and VHDL** — only the C++ path is exercised; no VHDL references in
  parser/docs/image. → Investigate: add a VHDL doxygen runtime fixture or close as unsupported.
- **#8 asn1scc integration** — `dockerfiles/asn1` exists but nothing references it
  (no parser, docs page, or workflow). → Investigate: wire it up or close as image-only.

## 🐛 bug

| # | Title | Action |
|---|-------|--------|
| 61 | Alternative image for binami git | **Fix** — replace `bitnamilegacy/git:latest` (hardcoded at `src/FetchPluginStepParser.cpp:47`) with a maintained image; update docs/snapshots. Breaks `fetch` for everyone on update. |
| 84 | Step with `only` does nothing when called by number | **Fix** (mislabeled; real bug) — step-selection bug when combining `only:` with `-N <n>`; add runtime regression test. |
| 30 | Failure when ssh public key is password protected | **Implement** — already has a full plan: `2026-07-23-ssh-passphrase-support-plan.md` (ssh-agent based). |

## ✨ enhancement

### Quick wins (small, well-scoped)

| # | Title | Action |
|---|-------|--------|
| 80 | Show g++ warning with color | **Implement** — pass `-fdiagnostics-color=always` in Cpp plugin |
| 1 | Replace default LaTeX engine | **Implement** — config option in Pandoc/Beamer (currently hardcoded `--pdf-engine=xelatex` at `PandocPluginStepParser.cpp:44`) |
| 88 | Option to disable strict host checking | **Implement** — pass-through env/option for ssh in generated scripts |
| 87 | Script readability (`: "${VAR:?msg}"`) | **Implement** — adopt pattern in generated required-env checks |
| 9 | Trap exit to print message | **Implement** — `trap` in generated script epilogue |
| 107 | Configurable log level | **Implement** — CLI flag/env mapped to spdlog level (helper sketch in issue) |
| 96 | Pull only used docker images | **Implement** — skip `docker pull` for skipped/`only`-filtered steps (`MicroCI.cpp:472`) |
| 86 | docker login before pipeline | **Implement** — optional login step from env creds |
| 85 + 97 | DockerHub → registry mirror / image rewrite | **Implement** — one feature: image-name mapping config (registry mirror) |
| 58 | Show latest version from GitHub | **Implement** — `--check-update` helper (API call in issue body) |
| 16 | Test for curl as required command | **Implement** — runtime test asserting the preflight check |
| 115 | chown optional in fetch plugin | **Implement** — small; pairs with `parseRunAs`/uid-gid work |
| 56 | chown for whole path in fetch | **Implement** — same area as #115 |
| 79 | Temporarily skip specific plugins | **Implement** — CLI/env override for step filtering |

### Medium features

| # | Title | Action |
|---|-------|--------|
| 83 | Asciidoc mathematical support | **Implement** — add `asciidoctor-mathematical` to asciidoc image |
| 81 | asciidoctor-lists support | **Implement** — same image, same PR |
| 74 | CTRF test report support | **Implement** — emit CTRF JSON alongside junit |
| 70 | JFrog plugin options | **Implement** — pass JFROG_* env vars documented in issue |
| 63 | Rust support | **Implement** — new parser + image (cargo) |
| 60 | shfmt formatting | **Implement** — format generated scripts / CI lint |
| 24 | Secret token protection | **Implement** — `bash +o history` around credential steps (minio-style) |
| 23 | hadolint support | **Implement** — new plugin (`hadolint/hadolint`) |
| 22 | clang-include-fixer | **Implement** — low priority, new plugin/step option |
| 66 | docker scout vulnerability check | **Implement** — CI job scanning published images |
| 4 | Run step only at branch/host | **Implement** — conditional steps (`when:`/env-based filtering) |
| 122 | GitLab workflow integration | **Implement** — documented SSH-key + pipeline example in issue; pairs with #6 |

### Investigate (verify-or-close candidates from Phase 1)

| # | Title | Finding |
|---|-------|---------|
| 7 | doxygen for C++ and VHDL | Doxygen image + plugin exist and work for C++; VHDL path untested/undocumented. Add a fixture or declare unsupported. |
| 8 | asn1scc integration | `dockerfiles/asn1` built but unreferenced by any parser/docs/workflow. Wire up or close. |

## 📚 documentation

| # | Title | Action |
|---|-------|--------|
| 130 | Translate mkdocs template | **Docs** — translate `258_plugin_template`-style mkdocs template to English |
| 111 | Reference microci-runner project | **Docs** — add related-projects section (small) |
| 112 | Reference microci-editor project | **Docs** — same batch |
| 113 | Reference microci-book project | **Docs** — same batch |
| 105 | Quick presentation using sent | **Docs** — onboarding banner/example page (small) |
| 78 | Insights for plantuml documentation | **Docs** — best-practices page (sequence-diagram guidelines in issue) |
| 57 | Usage of volumes | **Docs** — volumes feature already supported (`DockerVolume`); write usage page |
| 39 | Documentation for unattended update | **Docs** — crontab example (`microCI --update \| bash`) |
| 82 | Sync deepwiki | **Discard** (or automate) — external wiki sync; close as out-of-scope unless automated |

## ❓ Clarification block (ask before acting)

Grouped for one clarification pass — intent is unclear or scope is undecided:

| # | Title | Why unclear |
|---|-------|-------------|
| 133 | Encrypted environment file (age/sops) | Big design decision: new toolchain dep (age, sops, git PPA); encrypt `.env` vs `.microCI.yml`; key management story |
| 125 | Enforce yaml syntax for multiline | Body is only two screenshots; appears to be a YAML-editing UX complaint — need the actual failing config |
| 118 | Configuration via lua | Experimental `microCI.lua` exists untracked in repo — is this a wanted architecture direction? |
| 114 | External for cpp-httplib | No body — integrate as HTTP client for `fetch`? Vendor into `include/3rd`? |
| 119 + 120 | musl binary / remove OpenSSL | Feasibility unknown: audit what `-lcrypto` is actually used for; musl cross-build affects release pipeline. Decide together as one binary-size initiative |
| 62 | Support garage (object storage) | Is a Garage plugin just MinIO plugin + different endpoint flags, or separate? |
| 67 | RFC-style diagrams | Tool choice undecided (luismg protocol renderer vs plantuml-natten) |
| 75 | Copy all repository files from gitlab | Points at `FetchPluginStepParser.cpp:147` "can use an empty string" — need the use case |
| 90 | Cache management for docker images | Scope unclear: buildkit cache mounts vs layer caching policy vs cleanup |
| 14 | Dependency diagram for fetch plugin | Nice-to-have; which dependency types and when generated? |
| 132 | Header-only libs from awesome-hpp | Which libraries and for what purpose (fetch? test fixtures?) |

---

## Phases

### Phase 1 — Close implemented issues ✅ DONE (2026-12-08)
- 10 issues closed with evidence; #7 and #8 moved to Investigate (verification failed).

### Phase 2 — Bugs
- #61 (fetch image), #84 (`only` + `-N`), then #30 per its own plan.
- ✅ Verify: runtime tests pass; new regression test for #84; `fetch` step works on a fresh clone.

### Phase 3 — Quick wins
- Batch by area: Cpp colors (#80), Pandoc engine (#1), generated-script patterns (#87, #9),
  ssh option (#88), log level (#107), image pull/select (#96, #79), registry mirror (#85/#97),
  misc small (#58, #16, #115, #56).
- ✅ Verify: unit/snapshot/runtime suites green per change.

### Phase 4 — Medium features
- One issue → one branch/PR each; start with the ones sharing an image (#83+#81) and
  plugin families (#70, #23, #63, #74).
- ✅ Verify: new runtime fixture per feature; docs page per feature.

### Phase 5 — Documentation batch
- #130, #111/#112/#113, #105, #78, #57, #39 in one docs pass; discard #82.
- ✅ Verify: `mkdocs build` via microCI; pages linked from nav.

### Phase 6 — Clarification pass ⏸️
- Ask the reporter (or user) the questions in the clarification block, then re-triage
  each into implement/discard with a new phase.

## Notes
- Archive `2026-07-23-github-bug-fix-plan.md` after this plan's Phase 2 covers #61/#30.
- Repo hygiene reminder: untracked `microCI.lua` is referenced by #118 — decide keep or delete during clarification.