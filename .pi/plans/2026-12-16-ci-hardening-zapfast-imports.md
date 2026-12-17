# CI hardening plan — import zapfast patterns into microCI

> **Status:** candidate plan. Kept in `.pi/plans/` (untracked scratch —
> only `.pi/plans/archive` is gitignored, so do not `git add .pi/`).
> **Context:** comparison of `../zapfast/.github/` against
> `.github/workflows/` of microCI. Items 1–5 below were already merged in
> PR #145 (`61b6f59`, branch `ci_skip_docs_only`). This plan covers what
> remains.

## Already done (PR #145 — do not redo)

| Commit | Item |
|--------|------|
| `2e4fbbb` | Docs-only changes skip the build matrix (`paths-ignore`: `docs/**`, `**.md`, `help/**`, `include/help/**`) |
| `5b04fc3` | No branch filter kept on purpose (documented in comments) |
| `0bc823e` | Concurrency cancellation (`ci-<workflow>-<pr#\|ref>`, `cancel-in-progress: true`) |
| `2814194` | `publish-documentation.yml` paths filter (`docs/**`, `mkdocs.yml`, `src/**`) + `concurrency: group: pages`, `cancel-in-progress: false` |
| `cd0d7d4` | Tag provenance guard (`release-source` job; `release` needs it) |

Also verified: **tagged auto-releases already work** — a tag push fires
`c-cpp.yml` (no filter) and the `release` job's `marvinpinto/action-automatic-releases`
creates the tag release with assets and an auto-generated changelog
(confirmed on `v0.55.0`, bot-authored). Gaps: notes are the raw commit list,
not curated.

---

## Phase 1 — Pin single-header dependency downloads (security) — DO FIRST

**Problem:** `c-cpp.yml` (both `linux` and `windows` jobs) `wget`/`curl`s
argh.h, inja.hpp, inicpp.h, json.hpp from upstream `master`/`develop`
branches: mutable, unversioned, unchecksummed. A bad upstream push silently
enters every build.

**Plan:**
1. Pick exact upstream release tags/commits for each header:
   - `adishavit/argh` — latest release tag
   - `pantor/inja` — latest release tag
   - `Rookfighter/inifile-cpp` — tag or commit
   - `nlohmann/json` — latest **release** tag (not `develop`)
2. Download each once, record `sha256sum`.
3. Add `.github/dependency-headers.txt` (or a small script + table) with
   `URL|SHA256` rows.
4. Replace the wget/curl steps with a fetch script that downloads and
   verifies checksums, failing the build on mismatch.
5. (zapfast #12 flavor) optional policy step that fails if any
   `include/3rd/*.hpp` source URL drifts from the table.

**Verification:** run the fetch script locally; deliberately corrupt a hash
and confirm failure; open a test PR and watch CI build green.

## Phase 2 — Install-verification matrix for deb/rpm

**Problem:** `make deb rpm` runs on every push but the packages are never
installed or executed anywhere.

**Plan:**
1. New job `verify-packages` in `c-cpp.yml`, `needs: [linux]`, only on
   `push` (not PRs initially, or label-gated).
2. Matrix of clean containers: `debian:trixie-slim`, `debian:stable-slim`,
   `ubuntu:24.04`, `fedora:latest` (+ optionally the project's own
   `intmain/microci_cpp_compiler` image — dogfooding).
3. Steps: download artifacts → `apt-get install ./microci_*.deb` (or
   `dnf install ./microci-*.rpm`) → `microCI -v` and `microCI --help | head`.
4. Keep it under 10 min with `timeout-minutes`.

**Verification:** push to a scratch branch, confirm green matrix; break the
package version and confirm red.

## Phase 3 — Issue + PR templates (contributor experience)

**Plan:**
1. `.github/ISSUE_TEMPLATE/bug.yml` — required fields: `microCI -v` output,
   OS, the failing `.microCI.yml`, and `.microCI.log` (these are exactly
   what we ask for manually today). `render: text` for logs.
2. `.github/ISSUE_TEMPLATE/feature.yml` — problem/proposal checkboxes
   ("searched existing issues", "read docs/plugins docs").
3. `.github/ISSUE_TEMPLATE/config.yml` — `blank_issues_enabled: false` +
   links to microci.dev docs and AGENTS.md.
4. `.github/PULL_REQUEST_TEMPLATE.md` — Why / What changed / Verification,
   with checklist mirroring root `AGENTS.md` rules: regenerate snapshots
   after template changes, no committed build artifacts, docs registered
   as `--help` topics, `make -C docs && make -C src` after help edits.

**Verification:** open a draft issue/PR on GitHub to confirm the forms
render.

## Phase 4 — Mechanical hardening: permissions + timeouts

**Plan:**
1. Workflow-level `permissions: contents: read` on `c-cpp.yml`,
   `codeql.yml`, `docker-image.yml`, `publish-documentation.yml`
   (keep the existing per-job escalations: `release` keeps
   `contents: write`, CodeQL keeps `security-events: write`,
   docker keeps `packages`/registry auth via secrets).
2. `timeout-minutes` per job: linux 15, windows 15, release 10,
   release-source 5, verify-packages 10, docs 15.

**Verification:** `yaml.safe_load`; CI run on a test PR.

## Phase 5 — Windows job gating (PR/main tiering without branch filter)

**Problem:** Windows build runs on every PR (~1.5 min + runner cost).

**Plan:** gate the `windows` job with
`if: github.event_name == 'push' || contains(github.event.pull_request.labels.*.name, 'full-ci')`,
keeping the workflow trigger branch-free. Add a PR-label escape hatch for
when a PR genuinely needs Windows validation.

**Verification:** PR without label → windows skipped; add `full-ci` label →
runs.

## Phase 6 — Release automation polish

**Plan:**
1. Tag release as **draft**: after `release-source` passes, create the
   release with `--draft` (replace or wrap the marvinpinto tag behavior,
   or keep marvinpinto for `latest` only and use
   `softprops/action-gh-release` / `gh release create` for tags).
2. Small script (generalize `/tmp/update_releases.py` logic): on demand or
   via `workflow_dispatch` input `tag`, pull the `Changelog.md` section for
   that tag and `gh release edit --notes-file`.
3. Optional: `actions/attest-build-provenance` on the release assets
   (needs `id-token: write`, `attestations: write` on the release job).
4. Optional: IndexNow ping at the end of `publish-documentation.yml`.

**Verification:** tag a scratch `v0.0.0-test` on a branch off master →
guard must reject (not on master). Tag on master → draft release with
assets → script fills curated notes → publish.

## Explicitly not importing (N/A at microCI scale)

- Code signing environments, Flatpak, dual docs site (`/` + `/next`),
  triage/settle bots, native-packages reusable workflow, merge_group
  (unless merge queues are enabled), ccache (optional later if build time
  grows).

## Working agreements for all phases

- One commit per item; validate every workflow edit with
  `python3 -c "import yaml; yaml.safe_load(...)"`.
- Branch + PR unless told otherwise; ask before merging.
- Touch only `.github/**` (and the new template/script files) — no repo
  rules, no `AGENTS.md` edits unless a phase says so.
- Changelog: add entries under `[Unreleased]` per the Keep-a-Changelog
  rules in root `AGENTS.md`.
