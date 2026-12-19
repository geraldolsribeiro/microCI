---
title: "Support git fetch via ssh with private dns (issue #160)"
status: draft
created: "2026-12-19T07:12:31.898Z"
type: feature
---

# Support git fetch via ssh with private dns (#160)

The `fetch` plugin's `git_archive` currently uses `git archive --remote=<url>`
for every non-GitHub remote. Gitolite (and the issue's `ssh://gitolite/intmain/GrDateTime`
URL) does not support `git-upload-archive`, so this fails at runtime.

## Approach

- `src/FetchPluginStepParser.cpp`: for remote (non-offline, non-GitHub) git
  remotes, replace `git archive --remote=` with a shallow
  `git init` + `git fetch --depth=1 <url> <tag>` + local
  `git archive FETCH_HEAD <files> | tar ...` pipeline. Works with any Git
  server (gitolite, GitLab, Gitea), only requires upload-pack.
- `new/fetch.yml` + `test/snapshot_create_script/fetch/input.yml`: add the
  gitolite `ssh://` example from the issue.
- `docs/plugins/212_plugin_fetch.md`: document SSH/gitolite support;
  regenerate `help/fetch.txt` via `make -C docs`.
- Rebuild `bin/microCI` (`make -C src`), regenerate help embedding.
- Update snapshots (`make -C test update`) and run `make -C test`.
- Changelog entry under `[Unreleased]`.
- PR branch off `origin/master` (local master has an unrelated unpushed
  `.microCI.yml` commit).

## Verification

- `make -C src` builds cleanly.
- `make -C test` passes; snapshot diffs limited to fetch outputs.
- Generated script for `ssh://gitolite/...` item contains the fetch-based
  commands.