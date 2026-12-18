# microci-editor web UI

Single-file web UI for editing microCI pipelines, embedded into the microCI
binary: `microCI --editor` serves this file over HTTP (cpp-httplib).

- **Source:** <https://github.com/geraldolsribeiro/microci-editor>, asset
  `index.html` of the latest release (currently `v0.4.3`).
- **Do not edit by hand:** the file is a build artifact of the upstream
  project; local changes would be lost on the next refresh.
- **Refresh:** run the "Fetch microci-editor web UI" step of this pipeline
  (`microCI -u | bash`), then rebuild (`make -C src`) so the regenerated
  `include/editor/index.html.hpp` embeds the new UI.
- The file is tracked in git on purpose: the `xxd` build step consumes it and
  CI builds must not depend on a network fetch.