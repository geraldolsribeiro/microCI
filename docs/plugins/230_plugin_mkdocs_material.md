# 📚 mkdocs_material plugin

## Overview

The **microCI** `mkdocs_material` plugin builds and serves documentation sites with MkDocs Material.
Use it when documentation should be part of the same portable pipeline as the code and release process.

## Features

* **Build** — generates the static HTML site from `docs/` + `mkdocs.yml` (default output folder is `site/`).
* **Serve** — runs the local preview server (`mkdocs serve`) `localhost:8000`.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `mkdocs_material` plugin under `plugin`.

### Specific configuration

| Field    | Description                                                                                                                                                                                   |
| -------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `name`   | string, required. Must be `mkdocs_material`.                                                                                                                                                  |
| `action` | string, optional. mkdocs action (default `build`). `serve` runs `mkdocs serve --dev-addr=0.0.0.0:8000`; free-form actions are passed through verbatim, e.g. `build --site-dir folder_name`.   |
| `port`   | integer, optional. Local port published by the container (default `8000`).                                                                                                                    |

### Configuration notes

* The default image is `intmain/microci_mkdocs_material:0.4`.
* The network defaults to `host`; containers run with `--publish` on the configured port.
* The `serve` action prints only for the local preview; use `only: "serve"` to bind the step to the `-O serve` tag.
* The published port must be `<port>:8000` inside the container (the server always publishes 8000).

## Example

```yaml
steps:
      
  - name: "Build HTML documentation"
    description: "Build project documentation"
    plugin:
      name: "mkdocs_material"
      action: "build"

  - name: "Documentation preview http://localhost:8000 (Ctrl+C to stop)"
    description: "Serve documentation preview at port 8000"
    only: "serve"
    plugin:
      name: "mkdocs_material"
      action: "serve"
      port: 8000

  - name: "Publish documentation"
    description: "Publish documentation using git"
    ssh:
      copy_from: "${HOME}/.ssh"
      copy_to: "/root/.ssh"
    plugin:
      name: "git_publish"
      git_url: "ssh://git@someurl.com/site.git"
      copy_to: "/deploy"
      copy_from: "site"
      clean_before: true
```

Build into a custom folder:

```yaml
steps:
  - name: "Build documentation"
    plugin:
      name: "mkdocs_material"
      action: "build --site-dir folder_name"
```

## Notes

* Documentation source is `docs/` + `mkdocs.yml`; the generated site lives in `site/`.

--8<-- "docs/snippets/common-fields.md"
