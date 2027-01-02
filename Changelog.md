# Changelog

All notable changes to microCI, organized per release tag.
The format is inspired by [Keep a Changelog](https://keepachangelog.com/),
and versions follow [Semantic Versioning](https://semver.org/).

Each section lists the changes committed between the previous tag and the
tagged release. Latest changes on top.

## [Unreleased]

## [v0.62.0] - 2027-01-03

### Added

- Added sub-pipeline orchestration: a top-level `subpipelines:` key lists
  other directories that each carry their own `.microCI.yml`; `microCI | bash`
  generates an orchestrator script that enters each sub-directory, runs
  `microCI <params> | bash` there (binary resolved from `PATH`), appends the
  child `.microCI.log` to the parent log and fails the parent as soon as any
  sub-pipeline exits non-zero. `subpipelines:` is mutually exclusive with
  `steps:`, sub-pipeline directories are validated at generation time and
  nesting is supported (#183).
- Added the `--ignore-cache` option to force updating Docker images, bypassing the pull cache.
- Added install instructions to the cover page, pointing to the full install
  guide (#135).
- Added a note that the first Docker image pull may take a few minutes, in the
  generated script and in the default docker images documentation (#164).
- Added the `--log-level` option and the `MICROCI_LOG_LEVEL` environment
  variable to control console output verbosity; debug and info boxes are now
  hidden at the default `info` level (#107).
- Added the `--latest` flag, which prints the latest microCI release tag
  fetched from the GitHub releases API (#58).
- The `pandoc` plugin accepts a `pdf_engine` key to replace the default LaTeX
  engine (`xelatex`), passed to pandoc as `--pdf-engine` (#1).
- The `ssh` step field accepts `strict_host_checking: false`, which adds
  `-o StrictHostKeyChecking=no` to `GIT_SSH_COMMAND` for ephemeral CI
  environments where host keys change frequently (#88).
- The `fetch` plugin accepts `chown: false` to skip the ownership change of
  fetched files, and `chown_workspace: true` to chown the whole workspace path
  instead of each target individually (#115, #56).
- Added the `-s/--skip-plugin a,b` option to temporarily skip execution of the
  listed plugins (comma-separated) without editing the pipeline; the listed
  plugins' steps become no-ops and their docker images are not pulled (#79).
- Added the top-level `registry.replace` map to rewrite entire docker image
  names by exact whole-name substitution. It applies to the step-level
  `docker:` field, per-plugin default images and the global default image, so
  both the generated script and the `docker pull` list use the replaced names;
  useful for proxy/mirror registries and air-gapped environments (#97).

### Changed

- Improved preflight hints: the docker-missing message now matches the detected
  Linux distribution, and the missing `known_hosts` message shows the
  `ssh-keyscan` recipe (#162, #163).
- The `clang-format` plugin now checks the workspace for a `.clang-format`
  config file and warns when none is found, before formatting with the default
  style (#17).
- Step stdout and stderr are now both captured in `.microCI.log`, so stderr
  noise such as SSH server banners during `git fetch` no longer pollutes the
  step status line on the terminal (#104).
- The `docmd` plugin now prints the name of the file being generated before
  each conversion, so doc-extraction progress is visible in the step output
  and in `.microCI.log` (#166).
- The `cpp` plugin injects `GCC_COLORS=always` so compiler diagnostics keep
  their colors in piped CI logs; set `GCC_COLORS` in the step `envs` to
  override it (#80).
- The `fetch` and `git_publish` plugins now default to the
  `intmain/microci_git:latest` image, replacing the legacy
  `bitnamilegacy/git:latest`. The new image is built from `dockerfiles/git`
  in this repository and bundles bash, git, curl, tar, gzip, zip, unzip and
  ssh (#61).
- Split over-long `echo` lines in the generated script (the first-pull note and
  the ED25519 preflight hints) into multiple shorter commands.

### Fixed

- The `fetch` plugin now resolves file selectors for GitHub tags with a `v`
  prefix correctly: GitHub names the archive root folder `<repo>-<tag>`
  without the leading `v` (`v0.50.0` -> `microCI-0.50.0`), while the
  download URL keeps the full tag (#61).
- The generated script no longer pulls docker images that no executed step
  uses: the global default image is pulled only when a step resolves to it,
  steps skipped by `only:` conditions no longer register their `docker:`
  image for the pre-run pull, and with `--number`/`--hash` the unselected
  steps are not parsed at all, producing neither dead code nor dead pulls
  (#96).
- A step tagged with `only:` no longer becomes a no-op when it is selected
  explicitly with `--number`/`--hash`: the `only:` gate now applies only to
  normal full runs, so an explicit step selection overrides it (#84).

### Documentation

- Added a related projects page linking microci-runner and microci-book (#111, #113).

### Tests

- Added a runtime test that runs a generated script with a PATH lacking
  `curl`, asserting the preflight check fails early with the install hint
  and never executes the pipeline steps (#16).
- Added runtime tests for every `fetch` variant: `url` against a local HTTP
  server, `offline` tarballs with string `strip-components`, commit-hash
  pinning with folder skipping, plus `fetch_image_matrix`, a dual-image
  migration gate that runs all variants against both
  `bitnamilegacy/git:latest` and `intmain/microci_git:latest` and compares
  the resulting file lists (#61).

## [v0.61.0] - 2026-12-29

### Added

- Added the compiled `nodejs` plugin with the `intmain/microci_nodejs:latest` image, npm/npx command support, and TypeScript, React and Vue.js tooling.

## [v0.60.0] - 2026-12-22

### Added

- Nix flake packaging for x86_64-linux and aarch64-linux, including a Nix
  development shell and wrapped runtime tools.
- A Nix build step in the project microCI pipeline.

### Changed

- Linux builds can opt out of static linking with `USE_STATIC_LINKING=0`, which
  is used by the Nix package because nixpkgs supplies dynamic libraries.

## [v0.59.1] - 2026-12-20

### Changed

- Refreshed the bundled microci-editor web UI to v0.4.4.

## [v0.59.0] - 2026-12-19

### Added

- The banner now shows a `build:` line with the git describe output
  (`git describe --tags --always`), both in `microCI --help` and below the
  pipeline welcome box that generated scripts print (the tagline stays inside
  the box). The line is shown whenever build info is available, i.e. when
  building from a git checkout: dev builds show `vX.Y.Z-N-g<hash>`, release
  builds from an exact `v*` tag show the clean tag.
- The `fetch` plugin now supports Git servers reachable over SSH that do not
  implement `git-upload-archive`, such as gitolite: `git_archive` accepts
  URLs like `ssh://gitolite/intmain/GrDateTime` where the host is a Host
  alias in `~/.ssh/config` (#160).
- New step-level `if:` guard property: when the condition is false the step
  prints `SKIP (if condition not met)`, is recorded as skipped in the JSON
  output and the pipeline continues. Accepts context expressions
  (`env.NAME`, `git.branch`, `git.commitSha`, `git.origin`, `git.commitMsg`
  with `==`, `!=`, `&&`, `||` and leading `!`) that are translated to shell
  tests, or a verbatim raw shell condition for full power. `microCI -l`
  shows statically disabled steps (`if: false`) with the `[SKIP]`
  decorator.

### Changed

- `git_archive` of non-GitHub remotes (SSH and other Git servers) is now
  performed with a shallow `git fetch` followed by a local `git archive`,
  instead of `git archive --remote=`, which requires server-side support
  that many Git servers (e.g. gitolite) lack.

## [v0.58.0] - 2026-12-18

### Added

- `microCI --editor` now implements the microci-editor API v1 contract:
  `GET /api/v1/session`, `GET`/`PUT /api/v1/config` with optimistic
  concurrency (`If-Match` revisions, `.bak` backup on save) and
  `POST /api/v1/validate`, guarded by a per-run session token. Saves from
  the editor now land back in the pipeline file.
- `microCI --editor [-i file.yml]` resolves the input pipeline file first
  (`.microCI.yml` by default) and the editor loads and saves that file; a
  missing file aborts with `The input file '...' was not found`, the same
  rule as normal runs.

### Changed

- Refreshed the bundled microci-editor web UI to v0.4.3 (version badge in
  the top banner, GitHub link button, toolbar guide home page).

## [v0.57.0] - 2026-12-18

### Added

- `microCI --editor` starts a local server on http://127.0.0.1:10000 and
  serves the embedded microci-editor web UI, bundled into the binary via
  xxd; `GET /stop` shuts the server down from the browser; documented in
  the embedded editor docs page.
- cpp-httplib is vendored under `include/3rd/` and fetched pinned to
  release tag v0.71.0 by the project pipeline and the CI dependency
  fetch script.
- Spell check CI with typos (`.github/workflows/typos.yml` + `.typos.toml`),
  mirroring the microci-editor setup; exclusions documented per category.

### Changed

- The Debian package now depends on `docker.io` instead of `docker-ce`, so it
  can be installed from the standard Debian/Ubuntu repositories.

### Fixed

- Spelling fixes in user-facing and internal text: the generated-script
  footer, the bash pipeline template comment, an internal
  environment-variable loader function name, and several code comments and
  documentation pages; snapshot goldens and generated test scripts updated
  to match.
- Package verification workflow: install `curl` and CA certificates in the
  distro containers before downloading release assets, and fail loudly when a
  download fails or no assets match the release.

## [v0.56.0] - 2026-12-16

### Added

- CI hardening: policy check workflow (workflows parse, every job has a
  timeout, changelog ordering, version consistency) as a required-check
  candidate; per-job `timeout-minutes` across all workflows.
- CI hardening: single-header dependencies fetched pinned to release tags or
  commit SHAs and verified by SHA-256; Linux build container pinned by digest.
- CI hardening: ccache on the Linux build keyed by toolchain version and
  sources; SLSA build-provenance attestations for the release artifacts.
- New verification workflows: installer lifecycle (install, `--version`,
  uninstall on debian, ubuntu and alpine) and package verification (`.deb`
  via apt, `.rpm` via dnf) on every published release.
- CI hardening: IndexNow ping after the documentation deploy, with the key
  served from the site root; `settle-released-issues` workflow closing issues
  fixed by a released tag.
- CI hardening: documentation-only changes skip the build
  matrix, superseded runs are cancelled, deploys serialized with `group:
  pages`, and releases guarded by a tag provenance check.
- Funding documentation page (Patreon and Liberapay), linked from the docs
  index.
- `AGENTS.md`: Keep-a-Changelog rules for `Changelog.md`.

### Changed

- IndexNow ping sends a JSON body, the only format the API accepts.
- ccache key computed in shell, since `hashFiles()` fails in the containerized
  cache post step.

## [v0.55.0] - 2026-12-14

### Added

- Default docker images reference page, registered as a `--help` topic.
- Runtime and snapshot tests for the `poppler` and `unsafe` plugins.
- Predefined `GOPATH`, `GOCACHE`, `HOME` and `PATH` in the golang plugin
  (overridable via `envs`); `errcheck` lint step in the golang runtime test,
  with its non-zero exit documented as an intentional pipeline failure.
- `docs/AGENTS.md` guide for documentation work, including the
  commit-confirmation rule.
- Plugin index page and "What microCI does?" page; discoverability from the
  docs index.

### Changed

- Documentation reorganized into sub-folders: plugin pages moved to
  `docs/plugins/` (with `index.md` as the landing page) and third-party
  companion pages to `docs/integrations/`.
- `new/*.yml` templates synchronized with the plugin docs and parsers, with
  friendlier end-user comments; expanded `--8<--` snippet markers in help
  generation.
- Docs simplified: real common fields shown in every plugin example, wide
  parameter tables merged into two columns, embedded help shrunk with a
  colorless glow style.
- Sovereignty documentation rewritten around problem-by-problem mapping and
  air-gapped operation.
- GitHub integration doc enhanced using this project's own CI workflow;
  MkDocs exclusion fixed via `exclude_docs`.

### Fixed

- Bash plugin documentation clarified: `options` are shell flags passed to
  `bash` before `-c`, not arguments of the command.

## [v0.54.0] - 2026-12-09

### Added

- **Golang plugin** (`golang`): gofmt, vet, test and build steps with
  predefined toolchain environment.
- `USE_BIN_COMPRESSION` flag in `src/Makefile`, making UPX compression an
  explicit opt-in.
- `AGENTS.md` guide for AI coding agents.
- `golang_01` runtime test (format, vet, test, build) using the `envs` key.

## [v0.53.2] - 2026-12-08

### Added

- Step listing rendered with colors; ANSI regression tests.
- `run-as` parsing support for the `asciidoc` and `pandoc` plugins.

### Changed

- `install.sh` refactored, now generating and verifying a `sha256` checksum
  for integrity.
- Refreshed the `raspberry_pico` image (`pico-sdk-tools`) and the
  `cpp_compiler` image; refactored `cpp_01`, `unsafe` and `bash_04` tests.

### Fixed

- Path separator for the global environment filename on Linux.
- Download of the stable binary URL in the release workflow.

## [v0.53.1] - 2026-12-06

### Added

- CTAN mirror configuration for `tlmgr` in the LaTeX-based images.

## [v0.53.0] - 2026-12-06

### Added

- `stop` command.
- Helpful `--help` suggestion when `--new` is used without an argument.
- `cpp-httplib` as a bundled external library; automated help generation for
  external libraries.

## [v0.52.0] - 2026-11-26

### Added

- Custom `uid`/`gid` support for container execution, with tests; `HOME`
  environment variable used when available; `leveldb` added to the docker
  image.

### Changed

- `fetch` plugin ownership handling: skip chown for the current folder and
  restore ownership of the external folder afterwards.
- Windows CI workflow and release dependencies reworked.

### Fixed

- Missing libraries for the Windows compilation.

## [v0.51.2] - 2026-11-02

### Fixed

- Doxygen plugin handling.
- Binary updates are now atomic.

## [v0.51.1] - 2026-10-04

### Added

- ASCII fallback output for Windows; Windows ZIP archive named with version
  and architecture.

### Changed

- Windows builds no longer use UPX or strip; build upgraded to LLVM 23.
- CI execution enabled at any branch; fixed the LLVM apt list.

## [v0.51.0] - 2026-10-03

### Added

- **Windows builds** (#99).
- External C++ libraries: `fmt`, `spdlog`, `lyra` and `jwt-cpp`; external
  option documented.
- Only the docker images actually used by a pipeline are pulled (#96); the
  user's `.ssh/config` is honored instead of `/dev/null`.

### Changed

- `fmt::format` replaced by `std::format`.
- Docker installation documentation enhanced with platform-specific
  guidelines.

## [v0.50.0] - 2026-08-13

### Added

- External command for header-only libraries; execution of external
  pipelines with file-fetch checking.
- `arm64` platform for the docker images; `pandoc` image kept amd64-only.

### Changed

- Refreshed the `mkdocs_material` image and the Homebrew formula.

## [v0.49.1] - 2026-08-10

### Fixed

- Docker image builds for `ipp` and `pikchr`, now built through a dedicated
  GitHub workflow with `workflow_dispatch`; the workflow folder is watched
  for changes. Re-enabled the C++ build.

## [v0.49.0] - 2026-08-09

### Added

- **Unsafe mode**: run host commands outside containers, with validation of
  the required filename and command.

### Changed

- Test refactor and code cleanup; improved Makefile documentation.

## [v0.48.1] - 2026-08-05

### Added

- `intmain` basic dev/testing docker image (Debian stable, `ci-user`,
  `fakeroot`, `sudo`); support for SSH key types other than RSA; volumes
  example for the bash plugin; failure-propagation regression test;
  graceful handling of malformed `.env` files.

### Changed

- Docker run flags for tests tuned (`-it` removed, `--rm` added); images
  centered in the docs; asciidoc help and documentation updated.

## [v0.48.0] - 2026-07-05

### Added

- Option to temporarily skip execution of specific plugins (#79);
  `privileged` option; firmware loading for the Raspberry Pi Pico; `output`
  parameter for the AsciiDoc plugin.

### Fixed

- User input validation in the `fetch` plugin for GitHub (#77).

## [v0.47.0] - 2026-06-28

### Added

- **Asciidoc plugin** with tests; **Raspberry Pi Pico plugin** with image and
  tests; additional ANSI escape codes; beamer test.

### Changed

- Documentation theme colors and badges; refreshed `plantuml` and `doxygen`
  images; runtime helpers and JUnit helpers centralized and shared.

### Fixed

- `clang_html` formatter.

## [v0.46.0] - 2026-06-19

### Added

- Support for multiple numbered steps; console box messages replacing raw
  spdlog output; runtime test scaffold and structured snapshot test harness.

### Changed

- Test suites normalized, renamed and reporting standardized; broad code
  modernization (cppcheck `useStlAlgorithm` warnings addressed, parser loops
  rewritten with `std::transform`, explicit constructors, consistent param
  naming).

### Documentation

- Integration docs added; docs reorganized and renamed; `md_in_html`
  extension enabled.

## [v0.45.1] - 2026-06-16

### Added

- **C++ plugin** (`cpp`); ARM cross-compilation support; `asn1` plugin moved
  to dotnet 10.0; documentation for the default docker images; `.env` sample;
  download badge; Makefile publish target.

### Changed

- HTTPS used in the download URL.

### Removed

- gettext translation support.

## [v0.45.0] - 2026-06-13

### Added

- Cache for docker image pulls.

### Documentation

- Restructured documentation and positioning; simplified install guide with
  a quick start; quick start test added.

## [v0.44.0] - 2026-06-13

### Added

- Plugin help in the terminal; documentation for the `pandoc`,
  `clang-format`, `fetch`, `skip`, `minio`, `jfrog`, `clang-tidy`, `docmd`,
  `flawfinder`, `cppcheck`, `beamer` and `doxygen` plugins; Debian package;
  RPM package in GitLab CI; UPX in the debian dependencies target;
  `rebuild` make target; enhanced bash plugin documentation and test.

### Changed

- Project fully translated from Portuguese to English (docs, code and YAML
  recipes); CI moved to Node 24-compatible actions and a Debian trixie
  container; third-party libraries updated (inja, nlohmann/json); code
  modernized (`using namespace std` removed, header order fixed, formatting).

### Fixed

- `-n` option; missing `zstd`/`zlib`/`openssl` dependencies in CI; glow
  package not detected by apt; quote escaping in bash; duplicated header;
  improved bash parser error message.

## [v0.43.0] - 2026-05-13

### Added

- **JFrog plugin**; `install.sh` installation script; binary compression
  with UPX; code copies in the MkDocs documentation.

### Changed

- Updated Homebrew recipe.

### Fixed

- Docker image reference (`bitnamilegacy`).

## [v0.42.0] - 2026-03-15

### Added

- **Mermaid plugin**.
- CodeQL analysis workflow.

### Changed

- Network mode switched from bridge to host; Dockerfiles refreshed for
  cpp_compiler, cppcheck, plantuml and asn1; header-only dependencies
  updated; Makefile made less verbose with Debian dependency install;
  copyright year and funding sources updated; README refreshed.

## [v0.41.0] - 2025-10-09

### Added

- `-x` / `--hash` option, with an increased hash size to avoid collisions.
- Dedicated git docker image; default SSH key name taken from the environment
  when defined.

### Changed

- Docker images renamed from `bitnami` to `bitnamilegacy`.

### Fixed

- Checks for a null password entry and for password-protected SSH keys.

## [v0.40.3] - 2025-09-11

### Added

- Alternative global configuration folder via `-H` / `--home`.
- Homebrew Makefile with helper functions.

## [v0.40.2] - 2025-09-07

### Changed

- Header-only dependencies vendored into the repository.

## [v0.40.1] - 2025-09-07

### Documentation

- Split the target diagram.

## [v0.40.0] - 2025-09-06

### Added

- **macOS support**: arm64 build, macOS installer, Homebrew dependency tips
  and a macOS-specific random number generator; `libintl` used on macOS only.
- `--uninstall` option; `format` field for SSH; bundled `argh.h` and
  `inicpp.h` headers; clang tools upgraded to version 22 with an alternative
  setup.

## [v0.39.0] - 2025-05-21

### Added

- `yq` installed via apt, with an installation hint; AUTHORS file.

### Fixed

- `--config gitlab_ci` parameter; clang `-isystem` replaced by
  `--system-headers`; pandoc image replacement enabled for the plugin.

## [v0.38.0] - 2025-02-24

### Added

- `--update-dev` option.

### Changed

- Docker images are re-pulled even when a tag (e.g. `stable`) already exists
  locally.

### Fixed

- PlantUML path hotfix; refreshed plantuml and doxygen images; quoting and
  alignment fixes.

## [v0.37.0] - 2025-02-21

### Added

- Execute the Nth step; list steps (#37); random suffix for container names;
  check for ED25519 SSH keys; pre-release GitHub action; Dockerfile for poac.

## [v0.36.1] - 2025-02-17

### Fixed

- Issues #29, #30 and #31.

## [v0.36.0] - 2025-02-14

### Added

- Option to pass devices to `docker run` (#27).

### Changed

- PlantUML updated to v1.2024.7.

## [v0.35.0] - 2024-10-01

### Added

- **VHDL format plugin** (with uppercase option and a text editor in the ghdl
  image); Dockerfiles for OMNeT++ and GHDL; `doxyfile` and output folder
  options for the doxygen plugin.

## [v0.34.1] - 2024-09-24

### Added

- Import environment variables from gitlab-runner (#20); `checks` field for
  the clang-tidy plugin (refactored); `xmlstarlet` in the utils image.

### Changed

- Cppcheck XML report path changed; header files regenerated from YAML.

### Documentation

- Server configuration; running graphical applications inside the container.

## [v0.34.0] - 2024-09-19

### Added

- Issue #19; environment variables loaded from `HOME/.microCI.env`; doxygen
  warning log saved to the auditing folder; tests executed outside the
  pipeline.

### Fixed

- Doxygen plugin: image name, inline edition, graphviz support; flawfinder
  expansion refactored.

## [v0.33.1] - 2024-09-12

### Added

- `--clobber` option (#18); project badge; banner without the author's name.

### Fixed

- Issue #5.

## [v0.33.0] - 2024-09-09

### Added

- `gcc-arm-linux-gnueabi` toolchain; `--append-log` option; ASN.1 Dockerfile;
  environment loaded from `.env` and `.env.yml`; fetched files owned by the
  current user; project Makefile; `c-cpp.yml` CI workflow; HEAD used as a
  fetched tag.

### Changed

- `git_archive` fetches by git tag; microCI itself built with the
  `microci_cpp_compiler` image.

### Fixed

- Issue #10; parsing of environment files with short lines.

## [v0.32.0] - 2024-08-04

### Added

- GitLab configuration support; `font-hack-nerd`; executable moved to
  `/usr/bin/`.

### Fixed

- Font cache permissions.

### Documentation

- Private registry guide; dependency list and installation hints.

## [v0.31.0] - 2024-06-19

### Added

- **Template plugin** (tera-based YAML templating).

## [v0.30.0] - 2024-06-19

### Added

- **Pikchr plugin** (initial version); `options` support for the bash plugin;
  named containers; activity diagram generation; utils image; languages for
  docmd; script to publish to an internal registry.

### Changed

- Documentation and YAML fully translated to English; `microci_clang` merged
  into a new `microci_cpp_compiler` image based on GCC 14; package
  installation split in layers; base image updated before creating new ones;
  bitnami welcome message suppressed; size-optimized compilation.

### Fixed

- Deprecated `File.exists` call; updated docmd, plantuml and pandoc images
  and versions; invalid configuration detection.

## [v0.29.0] - 2024-02-20

### Added

- **docmd plugin**; update executed under sudo; docmd updated.

## [v0.28.0] - 2024-02-20

### Added

- MD5 implementation based on OpenSSL; check whether a docker image exists
  locally before pulling; log appended during docker update; line breaks in
  generated files; translation support started.

### Changed

- Size-optimized compilation; default gcc container upgraded to gcc:13;
  copyright headers updated; project translated to English.

## [v0.27.3] - 2023-09-13

### Fixed

- Publishing path; pandoc docker image updated.

## [v0.27.2] - 2023-01-10

### Added

- Specialized docker image for pandoc.

## [v0.27.1] - 2022-11-07

### Added

- Support for pandoc options and base path.

## [v0.27.0] - 2022-11-07

### Added

- **Pandoc plugin**.

## [v0.26.3] - 2022-10-24

### Fixed

- clang-html installation; upgrade to clang 16.

## [v0.26.2] - 2022-05-09

### Changed

- clang-tidy command moved to the `microci_clang` image.

## [v0.26.1] - 2022-05-09

### Changed

- New base docker image for cppcheck; clang-format taken from the
  `microci_clang` image.

## [v0.26.0] - 2022-05-02

### Added

- Offline mode.

## [v0.25.6] - 2022-04-27

### Fixed

- Publication attempt without modifications.

## [v0.25.5] - 2022-04-26

### Added

- `libasio-dev` and `libboost-all-dev` to the clang image.

### Fixed

- git_publish path for `git diff`.

## [v0.25.4] - 2022-04-25

### Added

- `update` option; doxygen plugin; minio running as a non-root user.

## [v0.25.3] - 2022-04-18

### Added

- `config` parameter for plantuml; plantuml style; `def_list` in the mkdocs
  material configuration.

### Fixed

- git_publish on empty repositories.

## [v0.25.1] - 2022-04-13

### Changed

- Refactoring.

## [v0.25.0] - 2022-04-12

### Added

- Branch selection in the git_publish plugin.

## [v0.24.0] - 2022-04-11

### Added

- **docker_build plugin**.

### Changed

- Error output redirected.

## [v0.23.0] - 2022-04-08

### Added

- Download of GitHub repositories.

## [v0.22.0] - 2022-04-08

### Added

- GitHub support in the fetch plugin; dockerfiles split per directory and
  renamed; images refreshed.

## [v0.21.0] - 2022-03-31

### Added

- **flawfinder plugin**.

## [v0.20.0] - 2022-03-28

### Added

- Default value for `network`; `microci_clang` image; bash plugin test; the
  download link points to the latest release.

## [v0.19.0] - 2022-03-25

### Added

- **minio plugin**; popper; docmd image and plantuml image with graphviz.

### Documentation

- Usage documentation for the plugins.

## [v0.18.0] - 2022-03-24

### Added

- Rudimentary observability.

### Fixed

- Id generation function; code formatting.

## [v0.17.0] - 2022-03-22

### Added

- **skip plugin**; `strip-components` option for fetch; base update functions.

## [v0.16.1] - 2022-03-22

### Added

- `RUN_AS` with a default parameter; pipeline steps executed as a user;
  documentation translation support.

## [v0.16.0] - 2022-03-21

### Changed

- Plugins refactored; functions for URL handling and downloading the latest
  version.

## [v0.15.2] - 2022-03-17

### Fixed

- SSH credential copy; network enabled for fetch.

## [v0.15.1] - 2022-03-17

### Added

- `GIT_SSH_COMMAND` defined when the SSH key cannot be copied.

### Fixed

- Pattern expansion in `git archive`; external files removed.

## [v0.15.0] - 2022-03-17

### Added

- **fetch plugin**.

## [v0.14.2] - 2022-03-16

### Fixed

- `slide-level` parameter.

## [v0.14.1] - 2022-03-15

### Added

- Template for creating beamer presentations.

## [v0.14.0] - 2022-03-15

### Added

- **beamer plugin**.

## [v0.13.0] - 2022-03-11

### Added

- clang-format file; network configuration.

## [v0.12.0] - 2022-03-10

### Added

- **clang-format** and **junit2html** plugins.

## [v0.11.1] - 2022-03-04

### Added

- Formatted Discord notification with icons and extracted title.

## [v0.11.0] - 2022-03-04

### Added

- Discord notification; initial script extraction.

## [v0.10.1] - 2022-03-02

### Fixed

- Extension handling for mkdocs_material.

## [v0.10.0] - 2022-03-02

### Added

- Support for multiple configuration files.

## [v0.9.0] - 2022-02-25

### Added

- **plantuml plugin**.

## [v0.8.0] - 2022-02-24

### Added

- **clang-tidy plugin**; custom mkdocs material image; options for cppcheck;
  templates for git_publish and cppcheck.

## [v0.7.0] - 2022-02-23

### Added

- **cppcheck plugin**.

## [v0.6.1] - 2022-02-21

### Fixed

- `chown` command bug.

## [v0.6.0] - 2022-02-21

### Added

- **git_publish plugin**; refactored SSH key copy; single quotes throughout.

## [v0.5.0] - 2022-02-15

### Added

- Volume mounting and SSH key copy; CodeQL analysis workflow; LICENSE.

## [v0.4.0] - 2022-02-14

### Added

- Docker images downloaded before the steps run; microCI bootstrapped by
  building itself with microCI; logo and license.

### Fixed

- Download command.

## [v0.3.0] - 2022-02-13

### Added

- **mkdocs_material plugin** with a serve port; arbitrary step execution
  (OnlyStep); configuration file creation.

## [v0.1.0] - 2022-02-11

### Added

- **git_deploy plugin**; parse method extracted for bash; error handling with
  color formatting; initial documentation.

## [v0.0.1] - 2022-02-10

### Added

- Initial release; static compilation.

[Unreleased]: https://github.com/geraldolsribeiro/microCI/compare/v0.62.0...HEAD
[v0.62.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.62.0
[v0.61.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.61.0
[v0.60.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.60.0
[v0.59.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.59.1
[v0.59.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.59.0
[v0.58.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.58.0
[v0.57.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.57.0
[v0.56.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.56.0
[v0.55.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.55.0
[v0.54.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.54.0
[v0.53.2]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.53.2
[v0.53.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.53.1
[v0.53.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.53.0
[v0.52.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.52.0
[v0.51.2]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.51.2
[v0.51.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.51.1
[v0.51.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.51.0
[v0.50.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.50.0
[v0.49.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.49.1
[v0.49.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.49.0
[v0.48.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.48.1
[v0.48.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.48.0
[v0.47.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.47.0
[v0.46.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.46.0
[v0.45.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.45.1
[v0.45.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.45.0
[v0.44.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.44.0
[v0.43.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.43.0
[v0.42.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.42.0
[v0.41.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.41.0
[v0.40.3]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.40.3
[v0.40.2]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.40.2
[v0.40.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.40.1
[v0.40.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.40.0
[v0.39.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.39.0
[v0.38.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.38.0
[v0.37.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.37.0
[v0.36.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.36.1
[v0.36.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.36.0
[v0.35.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.35.0
[v0.34.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.34.1
[v0.34.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.34.0
[v0.33.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.33.1
[v0.33.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.33.0
[v0.32.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.32.0
[v0.31.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.31.0
[v0.30.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.30.0
[v0.29.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.29.0
[v0.28.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.28.0
[v0.27.3]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.27.3
[v0.27.2]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.27.2
[v0.27.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.27.1
[v0.27.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.27.0
[v0.26.3]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.26.3
[v0.26.2]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.26.2
[v0.26.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.26.1
[v0.26.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.26.0
[v0.25.6]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.25.6
[v0.25.5]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.25.5
[v0.25.4]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.25.4
[v0.25.3]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.25.3
[v0.25.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.25.1
[v0.25.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.25.0
[v0.24.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.24.0
[v0.23.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.23.0
[v0.22.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.22.0
[v0.21.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.21.0
[v0.20.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.20.0
[v0.19.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.19.0
[v0.18.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.18.0
[v0.17.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.17.0
[v0.16.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.16.1
[v0.16.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.16.0
[v0.15.2]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.15.2
[v0.15.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.15.1
[v0.15.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.15.0
[v0.14.2]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.14.2
[v0.14.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.14.1
[v0.14.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.14.0
[v0.13.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.13.0
[v0.12.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.12.0
[v0.11.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.11.1
[v0.11.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.11.0
[v0.10.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.10.1
[v0.10.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.10.0
[v0.9.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.9.0
[v0.8.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.8.0
[v0.7.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.7.0
[v0.6.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.6.1
[v0.6.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.6.0
[v0.5.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.5.0
[v0.4.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.4.0
[v0.3.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.3.0
[v0.1.0]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.1.0
[v0.0.1]: https://github.com/geraldolsribeiro/microCI/releases/tag/v0.0.1
