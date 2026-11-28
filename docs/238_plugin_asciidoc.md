# 📚 AsciiDoc plugin

## Overview

The **microCI** `asciidoc` plugin converts AsciiDoc sources into HTML or other publishable formats.
Use it when AsciiDoc documentation needs to be built as part of the same portable pipeline as the rest of your workflow.

## Features

* **HTML / PDF output** — `asciidoctor` for HTML, `asciidoctor-pdf` for PDF.
* **Configurable destination** — `destination_dir` and `output` relative to it.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `asciidoc` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter         |            Type | Required | Description                                    |
|-------------------|----------------:|---------:|------------------------------------------------|
| `name`            |          string |      yes | Must be `asciidoc`.                            |
| `output_format`   |          string |       no | Output format (default `html`; `html`, `pdf`). |
| `destination_dir` |          string |       no | Destination dir (optional).                    |
| `output`          |          string |       no | Output file, relative to `destination_dir`.    |
| `input`           | array of string |       no | List of AsciiDoc source files.                 |

### Configuration notes

* `output_format: pdf` selects `asciidoctor-pdf`; any other value selects `asciidoctor`.
* Default image is `intmain/microci_asciidoc:latest`; network defaults to `host`.
* `output` is relative to `destination_dir`.

## Example

```yaml
steps:
  - name: "Generate HTML from AsciiDoc"
    description: "Description of this step"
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
