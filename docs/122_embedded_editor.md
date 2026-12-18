# Embedded editor

microCI ships with a built-in web editor for your pipelines. Running

```bash
microCI --editor
```

starts a local HTTP server and serves the editor at
<http://127.0.0.1:10000> — open it in your browser. Pass `-i file.yml` to
edit a specific pipeline (`.microCI.yml` by default). Press Ctrl-C — or open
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
* Keep drafts in your browser (`localStorage`) as a safety net.

The editor loads the pipeline file you pointed `--editor` at and **saves
back to it**: saves are written atomically, and the previous content is kept
next to it as a `.bak` file. The editor does not run the pipeline — save the
file and run `microCI | bash` as usual.

## How the editor talks to the server

The served page boots the editor in *embedded mode* through a bootstrap URL
fragment, and the editor then uses a small JSON API served by the same
process (the [API v1 contract](https://github.com/geraldolsribeiro/microci-editor/blob/main/docs/microci-integration.md)
from the microci-editor project):

| Route | Purpose |
| --- | --- |
| `GET /api/v1/session` | Session info and save capabilities. |
| `GET /api/v1/config` | The pipeline file as it is on disk, with an `ETag` revision. |
| `PUT /api/v1/config` | Conditional save; requires `If-Match` with the last known revision. |
| `POST /api/v1/validate` | Permissive validation hook (the editor validates client side). |

Every request must carry the per-run session token in the
`X-microCI-Token` header. Saves never overwrite blindly: if the file changed
on disk since the editor loaded it, the server answers `412` with the current
content, and the editor shows a conflict dialog instead of clobbering your
edits.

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
  machines, and there is no HTTPS. The session token is served on the same
  loopback page, so anyone who can reach the port can read and write the
  pipeline file or stop the server via `/stop`.
* The port is fixed; it is not configurable yet.
* If the pipeline file does not exist — no `.microCI.yml` in the current
  directory, or a `-i` file that is not there — `microCI --editor` reports
  `The input file '...' was not found` and exits, exactly like normal runs.