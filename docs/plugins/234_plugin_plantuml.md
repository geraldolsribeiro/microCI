# 📚 plantuml plugin

## Overview

The **microCI** `plantuml` plugin renders PlantUML diagrams from text sources.
Use it when architecture diagrams belong in the same portable workflow as the rest of the documentation.

## Features

* **Inline and file-based diagrams** — searches for inline plantuml in `.cpp` sources and `*.puml` files.
* **Multiple output types** — `svg`, `png` or `pdf`.
* **Style configuration** — common styles via a `.iuml` config file.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `plantuml` plugin under `plugin`.

### Specific configuration

| Field           | Description                                                                                             |
| --------------- | ------------------------------------------------------------------------------------------------------- |
| `name`          | string, required. Must be `plantuml`.                                                                   |
| `source`        | array of string, optional. Files/globs to scan (e.g. `src/**.cpp`, `docs/**.puml`).                     |
| `type`          | string, optional. Output format (default `png`; `svg`, `pdf`).                                          |
| `output_folder` | string, optional. Folder for generated diagrams (default `""`).                                         |
| `config`        | string, optional. Common styles (`.iuml` file); e.g. `docs/diagrams/skinparams.iuml`.                   |
| `options`       | array of string, optional. Additional plantuml options (default `-nometadata`, `-charset utf-8`, `-r`). |

### Configuration notes

* `source` uses recursive glob patterns; it can include both source code and `.puml` files.
* `options` replaces the default option list when provided.
* Default image is `intmain/microci_plantuml:latest`.

## Example

```yaml
steps:
  - name: "Build diagrams"
    description: "Build diagrams from textual description"
    docker: "intmain/microci_plantuml:latest"  # default image for this plugin
    network: none                              # default network for this plugin
    envs:
      MY_VAR: "value"                          # example environment variable
    plugin:
      name: "plantuml"
      source:
        - "src/**.cpp"
        - "docs/**.puml"
      type: svg
      output_folder: "docs/diagrams/"
      config: "docs/diagrams/skinparams.iuml"
```

## Notes

* Diagrams are written under `output_folder` in the workspace (`/microci_workspace/<output_folder>`).

--8<-- "docs/snippets/common-fields.md"
