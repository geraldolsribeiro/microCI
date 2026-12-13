# 📚 AsciiDoc plugin

## Overview

The **microCI** `asciidoc` plugin converts AsciiDoc sources into HTML or other publishable formats.
Use it when AsciiDoc documentation needs to be built as part of the same portable pipeline as the rest of your workflow.

## Features

* **HTML / PDF output** — `asciidoctor` for HTML, `asciidoctor-pdf` for PDF.
* **Configurable destination** — `destination_dir` and `output` relative to it.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `asciidoc` plugin under `plugin`.

### Specific configuration

|                   |                                                                  |
| ----------------- | ---------------------------------------------------------------- |
| `name`            | string; required. Must be `asciidoc`.                            |
| `output_format`   | string; optional. Output format (default `html`; `html`, `pdf`). |
| `destination_dir` | string; optional. Destination dir (optional).                    |
| `output`          | string; optional. Output file, relative to `destination_dir`.    |
| `input`           | array of string; optional. List of AsciiDoc source files.        |

### Configuration notes

* `output_format: pdf` selects `asciidoctor-pdf`; any other value selects `asciidoctor`.
* Default image is `intmain/microci_asciidoc:latest`; network defaults to `host`.
* `output` is relative to `destination_dir`.

## Example

```yaml
steps:
  - name: "Generate HTML from AsciiDoc"
    description: "Description of this step"
    docker: "intmain/microci_asciidoc:latest"  # default image for this plugin
    network: host                              # default network for this plugin
    envs:
      MY_VAR: "value"                          # example environment variable
    plugin:
      name: asciidoc
      output_format: html
      destination_dir: _book
      output: index.html
      input:
        - book/index.adoc
```

PDF version:

```yaml
steps:
  - name: "Generate PDF from AsciiDoc"
    plugin:
      name: asciidoc
      output_format: pdf
      destination_dir: _book
      output: index.pdf
      input:
        - book/index.adoc
```

## Notes

* Related image: `dockerfiles/asciidoc/README.md`.

--8<-- "docs/snippets/common-fields.md"
