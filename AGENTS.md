# AGENTS.md

Guidance for AI coding agents working in this repository.

## Project overview

**microCI** is a YAML-to-Bash CI/CD pipeline generator.
It reads a YAML pipeline (`.microCI.yml`), parses it with C++ plugin parsers,
and emits a plain Bash script that can run anywhere (locally, on CI servers, in
containers, air-gapped environments).
It is written in modern C++ (C++20) and distributed as a single binary (`bin/microCI`).

- License: MIT (keep the license header in new source files)
- Main language: C++20, with heavy use of Bash, YAML, and Markdown
- Version: defined as `#define microCI_version "x.y.z"` in `include/MicroCI.hpp`
  (bump this when making a release, e.g. commit "Bump version 0.53.2")

## Repository layout

| Path                                       | Purpose                                                                                                                                      |
|--------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------|
| `src/`                                     | C++ implementation. One `*PluginStepParser.cpp` per plugin, plus `MicroCI.cpp`, `MicroCIUtils.cpp`, `ConsoleBox.cpp`, `main.cpp`.            |
| `include/`                                 | Matching headers (`*PluginStepParser.hpp`).                                                                                                  |
| `include/3rd/`                              | Vendored single-header dependencies (inja, nlohmann/json, ini). Do not edit by hand. |
| `include/external/`                         | Header copies generated from `external/*.yml` (argh, cpp-httplib, doctest, fmt, jwt-cpp, lyra, nlohmann/json, spdlog). Generated — do not edit. |
| `bin/microCI`                              | Built single-file binary (committed).                                                                                                        |
| `.microCI.yml`                             | This project's own pipeline (dogfooding: build, clang-tidy, cppcheck, docs).                                                                 |
| `test/`                                    | Bash-based test suite: snapshot tests, per-plugin shell tests, `test/Makefile`.                                                              |
| `docs/`                                    | MkDocs-based documentation (`mkdocs.yml`); plugin pages in `docs/plugins/` (`210_plugin_bash.md`, ...), third-party companion pages in `docs/integrations/` (`150_github.md`, ...).                                   |
| `dockerfiles/`                             | Docker images used by plugins (e.g. cpp compiler image).                                                                                     |
| `external/*.yml`                           | YAML definitions for fetching external dependencies.                                                                                         |
| `new/`                                     | Example plugin YAML inputs.                                                                                                                  |
| `skills/`, `ai/`                           | AI agent skills (`microci-pipeline`, `microci-docs`) and agent task logs.                                                                    |
| `debian/`, `brew/`, `macos/`, `install.sh` | Packaging and installation.                                                                                                                  |
| `Changelog.md`                                | Release notes per tag, Keep-a-Changelog style. Edited by hand on releases — see "Changelog" below.                                            |

## Build

The canonical build (also used by this project's own pipeline):

```bash
make -C src          # build -> bin/microCI (default target: all)
make -C src clean
make -C src rebuild  # clean + rebuild
make -C src tidy     # clang-tidy on all sources
```

UPX compression is **off by default** (dev builds stay fast). Production/release
builds opt in explicitly:

```bash
make -C src USE_BIN_COMPRESSION=1   # stripped + UPX-compressed bin/microCI (production only)
```

The root `Makefile` bootstraps with microCI itself:

```bash
make build   # microCI -u | bash && microCI | bash  (generates and runs the pipeline)
make test    # runs test/Makefile
make deb     # build Debian package (requires equivs, alien)
make rpm
make publish # bin/microCI --number 7,9,11 | bash
```

Build details (see `src/Makefile` header):
- Cross-platform: Linux x86_64/ARM64, macOS ARM64, Windows (MSYS2 UCRT64).
- Sources are combined into a single compilation unit
  (`src/single_compilation_unit.cpp`); assets (YAML, Markdown, shell
  scripts) are embedded into the binary at build time (uses `xxd`).
- Dependencies: `g++`, `make`, `xxd`. On Debian/Ubuntu CI uses:
  `libspdlog-dev libyaml-cpp-dev libcrypto++-dev libssl-dev libzstd-dev zlib1g-dev`.
- The `header_only` target exists in `src/Makefile`.

After changing C++ code, always rebuild `bin/microCI` so the committed
binary matches the sources.

## Tests

Tests are Bash snapshot tests, not a C++ test runner:

```bash
make -C test        # run the snapshot test suite
make -C test update # regenerate expected output when behavior intentionally changes
```

- Snapshot directories live under `test/` (e.g. `snapshot_create_script/`,
  `snapshot_cmd_new/`, `snapshot_cmd_external/`); each has `test_all.sh`
  and `update_expected.sh`.
- Per-plugin shell tests are `test/*.sh` (bash, cpp, clang-tidy, pandoc, ...).
- Expected outputs are committed; only update them after confirming the
  new output is correct.
- CI runs on push and PRs (`.github/workflows/c-cpp.yml`): builds on
  Linux, Windows (MSYS2), then packages deb/rpm.

## Architecture: plugins

Each pipeline plugin is a pair of files following the `PluginStepParser`
base class:

- `include/<Name>PluginStepParser.hpp`
- `src/<Name>PluginStepParser.cpp`

Adding a new plugin means:

1. Create the parser pair modeled on an existing plugin.
2. Register it in `src/main.cpp`, which includes and wires up all parsers
   (see the `*PluginStepParser.hpp` includes and dispatch logic there).
3. Add example YAML under `new/` if applicable (this is the base file;
   the embedded `include/new/*.hpp` is generated).
4. Add documentation `docs/plugins/NNN_plugin_<name>.md` (numbered, next free
   number in the 2xx range), then run `make -C docs` to regenerate
   `help/<name>.txt`. Never write `help/*.txt` directly.
5. Add a test under `test/` (snapshot + expected output).
6. Update the plugin list in the README and `.microCI.yml` if relevant.

The project dogfoods itself: `microCI | bash` runs `.microCI.yml` to build,
lint, and generate docs for this very repo.

## Generated and third-party files: never edit

Only edit the **base/source files**. Everything below is generated or
vendored — regenerate it via its tool, never edit it by hand:

| Never edit (generated / vendored)                                          | Source of truth (edit this instead)                                                               |
|----------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------|
| `help/*.txt`                                                               | `docs/plugins/NNN_plugin_<name>.md` (rendered with `glow` by `docs/Makefile`: `make -C docs`)     |
| `include/help/`                                                            | `help/*.txt` (embedded with `xxd` by `src/Makefile`). Do not edit.                                |
| `include/new/`                                                             | `new/*.yml` / `new/*.md` (embedded with `xxd` by `src/Makefile`). Do not edit.                    |
| `include/sh/`                                                              | `sh/*.sh` (embedded with `xxd` by `src/Makefile`). Do not edit.                                   |
| `include/external.hpp`                                                     | `external/*.yml` (embedded with `xxd` by `src/Makefile`). Do not edit.                            |
| `include/3rd/`                                                             | Vendored single-header dependencies — do not touch at all                                         |
| `include/external/*.hpp`                                                   | `external/*.yml` (generated by `src/Makefile`)                                                    |
| `src/single_compilation_unit.cpp`                                          | Auto-generated list of `src/*.cpp` (do not hand-edit)                                             |
| `docs/120_help.md`, `docs/microCI_activity_diagram.puml`, `docs/diagrams/` | Generated by `docs/Makefile` from `bin/microCI`                                                   |
| `site/`                                                                    | Generated by MkDocs from `docs/` (`make -C docs` or the pipeline). Do not edit.                   |
| `auditing/`                                                                | Generated audit reports (clang-tidy, cppcheck, flawfinder) produced by the pipeline. Do not edit. |
| `bin/microCI`                                                              | Build artifact — rebuild with `make -C src`, don't edit                                           |
| `test/**/expected*` snapshot outputs                                       | Regenerate with `make -C test update` after verifying changes                                     |
| `README.md`                                                                | Generated from `docs/index.md`                                                                    |

Base files that ARE edited by hand: `src/*.cpp`, `include/*.hpp`
(non-vendored), `new/*.yml`, `sh/*.sh`, `external/*.yml`,
`docs/NNN_*.md`, `test/` scripts and inputs, packaging files,
`AGENTS.md`.

**Do NOT edit `.microCI.yml`** unless the user explicitly asks for it —
it is this repo's own pipeline configuration, treated as read-only by
agents.

## Changelog (`Changelog.md`)

The project changelog follows [Keep a Changelog](https://keepachangelog.com/)
with Semantic Versioning. Rules when updating it:

- One `## [x.y.z] - YYYY-MM-DD` section per release tag, plus an
  `[Unreleased]` section at the top for changes on `master` since the last
  tag. Latest release on top (reverse chronological).
- Inside each section, group entries under `### Added`, `### Changed`,
  `### Fixed`, `### Documentation`, `### Tests`, `### Removed` (only the
  groups that apply).
- Derive entries from the commit messages between tags
  (`git log --no-merges <prev>..<tag>`). When a message is vague, inspect the
  commit diff and describe what actually changed.
- Deduplicate: repeated per-item commits inside one release (e.g. a dozen
  "Add plugin documentation - X") collapse into a single bullet listing all
  items. Never repeat the same change in two sections.
- Keep issue references (`#NN`) that appear in commit messages.
- End the file with link definitions, one per version:
  `[x.y.z]: https://github.com/geraldolsribeiro/microCI/releases/tag/x.y.z`
  plus `[Unreleased]: .../compare/<latest>...HEAD`.
- On a version bump, rename `[Unreleased]` to the new version (with the date)
  and update the link definitions — never leave the same content under both.

## Code style

- Formatting: `.clang-format` — Google style, 2-space tabs (no tabs),
  120-column limit, aligned consecutive assignments, right pointer
  alignment, sorted includes. Run clang-format before committing.
- Checks enforced in the project's own pipeline: clang-tidy
  (`modernize-*`, `bugprone-*`, `performance-*`), cppcheck. Run
  `make -C src tidy` when practical.
- New files: include the MIT license header (match existing files in `src/`).

## Conventions

- Ask for confirmation before committing, unless explicitly told otherwise.
- Commit messages: short imperative summaries, capitalized
  (e.g. "Refact install.sh", "Bump version 0.53.2").
- Docs use MkDocs Material with numbered filenames; keep numbering when
  adding docs pages.
- See "Generated and third-party files: never edit" above: ignore
  generated files (`help/*.txt`, `include/help/`, `include/new/`,
  `include/sh/`, `include/external/`, `single_compilation_unit.cpp`,
  `site/`, `bin/microCI`, `auditing/`) and 3rd-party
  files (`include/3rd/`);
  only edit base files.
- Keep changes focused; run `make -C src && make -C test` before committing
  C++ or parser changes.
