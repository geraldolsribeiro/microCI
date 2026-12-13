# ⚙️ poppler plugin

## Overview

The **microCI** `poppler` plugin converts PDF pages to JPG using the `pdftoppm` tool from the Poppler library.
It is a **configuration-based step**, not a step plugin: see the example in `new/poppler.yml` for a `bash` step running the `intmain/microci_poppler:latest` image.

## Features

* **PDF → JPG** — `pdftoppm` converts PDF pages to JPEG images.

## Setup and configuration

Add a pipeline step in `.microCI.yml` using the `bash` plugin with a Poppler image.

### Specific configuration (bash step with Poppler)

|          |                                                                          |
| -------- | ------------------------------------------------------------------------ |
| `docker` | string; optional. `intmain/microci_poppler:latest` (recommended).        |
| `name`   | string; required. Must be `bash` (no dedicated `poppler` plugin exists). |
| `sh`     | string; conditional. `pdftoppm`-based script inside the container.       |

### Configuration notes

* The plugin has no dedicated parser in `src/`; use the `bash` plugin with the Poppler image.

## Example

```yaml
steps:
  - name: "Convert PDF to JPG"
    description: "Description of this step"
    docker: intmain/microci_poppler:latest    # default image for poppler steps
    network: none                             # default network (bash plugin)
    envs:
      MY_VAR: "value"                         # example environment variable
    plugin:
      name: "bash"
      sh: |
        cd docs/assets
        pdftoppm repository-open-graph.pdf repository-open-graph -jpeg
```

## Notes

* Outputs Land the JPEG files under the `docs/assets` folder (relative to workspace).

--8<-- "docs/snippets/common-fields.md"
