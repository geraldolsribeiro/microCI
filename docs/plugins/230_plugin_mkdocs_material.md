# 📚 mkdocs_material plugin

## Overview

The **microCI** `mkdocs_material` plugin builds and serves documentation sites with MkDocs Material.
Use it when documentation should be part of the same portable pipeline as the code and release process.

## Features

* **Build** — generates the static HTML site from `docs/` + `mkdocs.yml` (site output `site/`).
* **Serve** — runs the local preview server (`mkdocs serve`), publishing `<port>:8000` and serving on `0.0.0.0`.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `mkdocs_material` plugin under `plugin`.

### Specific configuration

| Field    | Description                                                                                                                                                                                   |
| -------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `name`   | string, required. Must be `mkdocs_material`.                                                                                                                                                  |
| `action` | string, optional. mkdocs action (default `build`). `serve` runs `mkdocs serve --dev-addr=0.0.0.0:8000`; free-form actions are passed through verbatim, e.g. `build --site-dir nome_da_pasta`. |
| `port`   | string, optional. Local port published by the container (default `8000`).                                                                                                                     |

### Configuration notes

* The default image is `intmain/microci_mkdocs_material:0.4`.
* The network defaults to `host`; containers run with `--publish` on the configured port.
* The `serve` action prints only for the local preview; use `only: "serve"` to bind the step to the `-O serve` tag.
* The published port must be `<port>:8000` inside the container (the server always publishes 8000).

## Example

```yaml
steps:
  - name: "Build documentation"
    description: "Description of this step"
    docker: "intmain/microci_mkdocs_material:0.4"  # default image for this plugin
    network: host                                  # default network for this plugin
    envs:
      MY_VAR: "value"                              # example environment variable
    plugin:
      name: "mkdocs_material"
      action: "build"
```

Build into a custom folder:

```yaml
steps:
  - name: "Build documentation"
    plugin:
      name: "mkdocs_material"
      action: "build --site-dir nome_da_pasta"
```

Local preview:

```yaml
steps:
  - name: "Launch local documentation server 127.0.0.1:8000"
    only: "serve"
    network: host
    plugin:
      name: "mkdocs_material"
      action: "serve"
      port: 8000
```

## Notes

* Documentation source is `docs/` + `mkdocs.yml`; the generated site lives in `site/`.

--8<-- "docs/snippets/common-fields.md"
