# 📚 pandoc plugin

## Overview

The **microCI** `pandoc` plugin converts documents into other formats during a pipeline run.
Use it when documentation, release notes, or publishing outputs need to be generated as part of the same portable workflow.

## Features

* **Document conversion** — Markdown / other pandoc-supported formats into PDF / other outputs.
* **Default engine** — `--pdf-engine=xelatex` is used by default (pdflatex is not designed for unicode).

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `pandoc` plugin under `plugin`.

### Specific configuration

| Field       | Description                                                                                      |
| ----------- | ------------------------------------------------------------------------------------------------ |
| `name`      | string, required. Must be `pandoc`.                                                              |
| `inputs`    | array of string, optional. List of input files converted (default: none).                        |
| `output`    | string, optional. Output file (default `output.pdf`).                                            |
| `base_path` | string, optional. Subdirectory inside the workspace used as the working directory (default `.`). |
| `pdf_engine` | string, optional. LaTeX engine passed to pandoc as `--pdf-engine` (default `xelatex`).           |
| `options`   | array of string, optional. Extra pandoc options.                                                 |

### Configuration notes

* The output is written relative to `base_path` inside the container.
* Default image is `intmain/microci_pandoc:latest`; network defaults to `host`.
* `options` replaces the default engine list when present — include `--pdf-engine=xelatex` explicitly if you want it.

## Example

```yaml
steps:
  - name: "Generate PDF from Markdown"
    description: "Convert README.md to PDF."
    docker: "intmain/microci_pandoc:latest"  # default image for this plugin
    network: host                            # default network for this plugin
    envs:
      MY_VAR: "value"                        # example environment variable
    plugin:
      name: pandoc
      base_path: .
      inputs:
        - README.md
      output: README.pdf
      options:
        - --standalone
        - --toc
        - --number-sections
        - --pdf-engine=xelatex
```

## Notes

* Supports any pandoc-supported input format.

--8<-- "docs/snippets/common-fields.md"
