# 📚 pandoc plugin

## Overview

The **microCI** `pandoc` plugin converts documents into other formats during a pipeline run.
Use it when documentation, release notes, or publishing outputs need to be generated as part of the same portable workflow.

## Features

* **Document conversion** — Markdown / other pandoc-supported formats into PDF / other outputs.
* **Default engine** — `--pdf-engine=xelatex` is used by default (pdflatex is not designed for unicode).

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `pandoc` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter   |            Type | Required | Description                                                                    |
|-------------|----------------:|---------:|--------------------------------------------------------------------------------|
| `name`      |          string |      yes | Must be `pandoc`.                                                              |
| `inputs`    | array of string |       no | List of input files converted (default: none).                                 |
| `output`    |          string |       no | Output file (default `output.pdf`).                                            |
| `base_path` |          string |       no | Subdirectory inside the workspace used as the working directory (default `.`). |
| `options`   | array of string |       no | Extra pandoc options (default `--pdf-engine=xelatex`).                         |

### Configuration notes

* The output is written relative to `base_path` inside the container.
* Default image is `intmain/microci_pandoc:latest`; network defaults to `host`.
* `options` replaces the default engine list when present — include `--pdf-engine=xelatex` explicitly if you want it.

## Example

```yaml
steps:
  - name: "Generate PDF from Markdown"
    description: "Convert README.md to PDF."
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
