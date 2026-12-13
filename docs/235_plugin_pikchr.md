# 📚 pikchr plugin

## Overview

The **microCI** `pikchr` plugin renders diagrams from Pikchr source.
Use it when diagrams should be generated as part of the same reproducible pipeline as the documentation.

## Features

* **Pikchr diagrams** — converts `*.pikchr` sources to SVG/PNG/PDF in the workspace.
* **Format validation** — `type` must be `svg`, `png` or `pdf`.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `pikchr` plugin under `plugin`.

### Specific configuration

|                 |                                                                                 |
| --------------- | ------------------------------------------------------------------------------- |
| `name`          | string; required. Must be `pikchr`.                                             |
| `source`        | array of string; optional. Files/globs to scan (e.g. `docs/diagrams/*.pikchr`). |
| `type`          | string; optional. Output format (default `svg`; `svg` or `png` or `pdf`).       |
| `output_folder` | string; optional. Folder for saving generated diagrams (default `""`).          |

### Configuration notes

* `source` uses glob patterns; `.pikchr` files are processed in the same directory.
* `type` rejects unknown values with an error.
* Default image is `intmain/microci_pikchr:latest`.

## Example

```yaml
steps:
  - name: "Build diagrams"
    description: "Build diagrams from textual description"
    docker: "intmain/microci_pikchr:latest"  # default image for this plugin
    network: none                            # default network for this plugin
    envs:
      MY_VAR: "value"                        # example environment variable
    plugin:
      name: "pikchr"
      source:
        - "docs/diagrams/*.pikchr"
      type: svg
      output_folder: "docs/diagrams/"
```

## Notes

* Diagrams are written next to their source files.

--8<-- "docs/snippets/common-fields.md"
