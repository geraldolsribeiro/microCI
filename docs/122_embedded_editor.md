# Embedded editor

microCI ships with a built-in web editor for your pipelines. Running

```bash
microCI --editor
```

starts a local HTTP server and opens the editor in your browser at
<http://127.0.0.1:10000>. Press Ctrl-C — or open
<http://127.0.0.1:10000/stop> in the browser — to stop the server.

The editor UI is the [microci-editor](https://github.com/geraldolsribeiro/microci-editor)
project, a standalone single-file web application that edits `.microCI.yml`
pipelines. Its latest release (`index.html`) is embedded into the microCI
binary at build time, so the editor works offline and needs no extra
installation.

## What you can do

* Edit `.microCI.yml` pipelines in a structured step editor or in the
  CodeMirror source pane, with schema-typed property controls and
  diagnostics.
* Keep every comment, anchor, alias and quoting style you did not touch:
  edits are applied to the YAML AST, never through a JSON round-trip.
* Keep drafts in your browser (`localStorage`); your pipeline never leaves
  your machine.

The editor does not run the pipeline — save the file and run
`microCI | bash` as usual.

## Where the UI comes from

The embedded `index.html` is fetched from the
[microci-editor](https://github.com/geraldolsribeiro/microci-editor)
releases by the microCI pipeline itself (see the "Fetch microci-editor web
UI" step in `.microCI.yml`). To refresh the embedded UI, run:

```bash
microCI -u | bash
```

and rebuild. The file under `editor/` is committed in the repository so the
build is reproducible and offline.

## Limitations

* The server binds to `127.0.0.1:10000` only — it is not reachable from other
  machines, and there is no authentication or HTTPS. Anyone who can reach the
  loopback port can stop the server via `/stop`.
* The port is fixed; it is not configurable yet.
* The editor runs in standalone mode (browser-local drafts). The
  [microci-editor](https://github.com/geraldolsribeiro/microci-editor)
  project also defines an embedded mode with a server-side config API, which
  is not implemented by `microCI --editor` yet.