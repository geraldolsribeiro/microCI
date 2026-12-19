---
title: "microCI editor feature: --editor HTTP server + cpp-httplib dependency"
status: draft
created: "2026-12-17T19:25:29.828Z"
updated: "2026-12-17T20:21:03.009Z"
type: feature
---

## Goal

`microCI --editor` starts a local HTTP server (cpp-httplib) that serves the
embedded [microci-editor](https://github.com/geraldolsribeiro/microci-editor)
web UI, so the pipeline and the pipeline editor ship in a single binary. The
web UI file and the cpp-httplib dependency are injected into the repository by
microCI's own pipeline (`.microCI.yml`) and by the pinned CI fetch script.

**Removed in review:** the `--external` merge-behavior consolidation in
`mergeTemplateToFile()` (was Phase 2) — `--external` keeps today's
append-at-EOF + `PLEASE MERGE` behavior for every template. The standalone
"refresh entry" phase was folded into the web-UI phase (items 3–5).

Branch: `editor_feature` (off `master`). One commit per numbered item.

## Phase 1 – Vendored header via the pinned CI path

1. **`.github/scripts/fetch-dependency-headers.sh`** — add a pinned entry
   `httplib.h | https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.71.0/httplib.h |
   <sha256> | include/3rd/httplib.h`. *(Done in `5644b86`.)*
2. Fetch the file once (`curl` from the pinned tag) and commit
   `include/3rd/httplib.h` (928483 bytes, sha256 verified). *(Done in `3bb97a9`.)*

## Phase 2 – Web UI in the repo + refresh entries in the pipeline

3. **`.microCI.yml`** — add the cpp-httplib entry to the existing
   "Download project dependencies" step (`plugin: fetch`, `target:
   include/3rd/`), pinned to the *same* tag v0.71.0 and identical URL string
   as the CI script; upgrading means bumping the tag in both places.
   *(Done in `34927ed` + consolidation `3fa85ee`.)*
4. **`.microCI.yml`** — new step "Fetch microci-editor web UI"
   (`plugin: fetch`, `target: editor/`, microci-editor
   `releases/latest/download/index.html`). *(Done in `973bc3a`.)*
5. Commit the fetched artifact: `editor/index.html` (~1.5 MB, single-file
   UI from microci-editor release `v0.4.1`) plus `editor/README.md`;
   tracked in git so the `xxd` build never needs network. *(Done in `e69a4ba`.)*

## Phase 3 – Embed the web UI with xxd

6. **`src/Makefile`** — rule `../include/editor/%.hpp: ../editor/%` following
   the existing generated-header pattern; symbols follow the path-prefixed
   xxd convention: `___editor_index_html[]` / `___editor_index_html_len`.
   *(Done — Makefile rule + `a09bc52` generated header.)*
7. Commit the generated `include/editor/index.html.hpp` (9.3 MB). *(Done.)*

## Phase 4 – CLI flag and server

8. **`src/main.cpp`**: include the embedded header; `--editor` in argh +
   help text; `httplib::Server` serving `/` and `/index.html` with
   `Content-Type: text/html; charset=utf-8`; bind `127.0.0.1:10000`;
   clear error + non-zero exit on bind failure; SIGINT/SIGTERM wired to
   `svr.stop()` (cpp-httplib 0.71 installs no handler). *(Done in `0b058e7`
   + port change `0fa76b5`.)*
9. Regenerate the help goldens `test/help.txt` and `docs/120_help.md` —
   only the new `--editor` line changes. *(Done in `ca7aad9`.)*

## Phase 5 – Hygiene

10. **`.typos.toml`** — `extend-exclude` for `editor/index.html` and
    `include/editor/`. *(Done in `596a494`.)*

## Phase 6 – Runtime test

11. **`test/runtime/editor_01/test.sh`** — start `microCI --editor` in the
    background, curl `http://127.0.0.1:10000/`, assert the `<title>`,
    check `/index.html`, assert clean exit after SIGINT; auto-discovered by
    `test_all.sh`. *(Done in `28a9ee4`, PASS in the full suite.)*

## Phase 7 – Docs, changelog, verification, PR

12. **`Changelog.md`** `[Unreleased]` → `### Added`: the `--editor` web UI
    and the pinned cpp-httplib vendor. *(Done in `71fc1a2`.)*
13. **`docs/122_embedded_editor.md`** embedded editor page, linked from
    `docs/index.md` + README sed mirror; standalone mode only, embedded
    API mode documented as not implemented. *(Done in `37eb7f3`.)*
14. Verification: clean `make -C src` OK (only pre-existing static-link
    warnings); `--editor` curl round trip + SIGINT exit 0; web-UI fetch
    step idempotent (sha256 of `releases/latest` asset == tracked file);
    `/tmp/typos` clean; `check-repo-policy.py` OK (8 workflows, 88
    changelog sections); snapshot suites 26/24/8 pass; runtime suite
    21 pass / 0 fail (incl. editor_01). *(Done.)*
15. Push `editor_feature`, open PR against `master`, wait for checks, ask
    before merging.

## Out of scope

- Changes to microci-editor itself.
- Packaging (deb/rpm) updates — no new runtime dependency is introduced.
- Port configuration flag / HTTPS.
- Consolidating `--external` merge behavior in `mergeTemplateToFile()`
  (removed from the plan in review).
- **`external/cpp-httplib.yml` and everything derived from it**
  (`include/external/cpp-httplib.hpp`, the `--external cpp-httplib`
  registration): the `--external` template stays as-is and keeps fetching
  into `external/include` for user projects. This feature only adds the
  vendored copy under `include/3rd/`.

## Decisions

- Server binds `127.0.0.1:10000` — 8080 was rejected because it collides
  with common services (and the local Strata server); the user chose 10000.
  No browser auto-open. SIGINT/SIGTERM are wired to `svr.stop()` so
  Ctrl-C actually stops the server (cpp-httplib 0.71 installs no handler).