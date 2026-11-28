# 📚 docmd plugin

## Overview

The **microCI** `docmd` plugin generates Markdown documentation from source files.
Use it when documentation should be extracted from the same portable pipeline as the rest of your workflow.

## Features

* **Source-to-Markdown** — reads source files, extracts structured documentation, and writes Markdown output.
* **Format support** — `bash`, `c++`, `coffee`, `conf`, `grdb`, `makefile`, `nginx`, `python`, `ruby`, `rust`, `scss`, `systemd`, `vim`, `yaml`.
* **Banner and details** — optional table-of-contents, details tags, source filename print, and banner rendering.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `docmd` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter     |                           Type | Required | Description                                                                                                                         |
|---------------|-------------------------------:|---------:|-------------------------------------------------------------------------------------------------------------------------------------|
| `name`        |                         string |      yes | Must be `docmd`.                                                                                                                    |
| `toc`         |                           bool |       no | Enable/disable table of contents (default `false`).                                                                                 |
| `details`     |                           bool |       no | Enable/disable HTML `<details>` tags (default `false`).                                                                             |
| `show_source` |                           bool |       no | Enable/disable printing the source filename (default `false`).                                                                      |
| `show_banner` |                           bool |       no | Enable/disable banner (default `true`).                                                                                             |
| `items`       | array of [lang, input, output] |      yes | Documentation items to generate. `lang` is one of the available formats; `input` is the source file; `output` is the Markdown file. |

### Configuration notes

* The key is `details`, not `show_details` — `show_details` is silently ignored by the parser.
* Each item is a three-element sequence: `[ 'yaml', 'new/bash.yml', 'docs/plugin_bash.md' ]`.
* The `toc`, `details`, `show_source`, `show_banner` flags map to `DOCMD_TOC`, `DOCMD_DETAILS`, `DOCMD_SHOW_SOURCE`, `DOCMD_SHOW_BANNER` and are injected as environment variables.
* Default image is `intmain/microci_docmd:0.3`.

## Example

```yaml
steps:
  - name: "Extract documentation"
    description: "Extract documentation from source code to a markdown file"
    plugin:
      name: "docmd"
      toc: false
      details: false
      show_source: false
      show_banner: true
      items:
        - [ 'yaml', 'new/bash.yml', 'docs/plugin_bash.md' ]
        - [ 'c++',  'input_filename.cpp', 'output_filename_cpp.md' ]
```

## Notes

* microCI's own documentation is generated with `intmain_docmd` from the source files below.
