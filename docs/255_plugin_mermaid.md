# 📚 mermaid plugin

## Overview

The **microCI** `mermaid` plugin generates diagrams from mermaid scripts.
Use it when diagrams should be rendered as part of the same portable workflow as the rest of the documentation.

## Features

* **Diagram rendering** — mermaid input files converted to `png`, `svg` or `pdf`.
* **Optional styling** — free-form `options` (theme, width, height, background, config, CSS, svgId, scale, pdfFit, puppeteerConfigFile).

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `mermaid` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter       |            Type | Required | Description                                                                                                                         |
|-----------------|----------------:|---------:|-------------------------------------------------------------------------------------------------------------------------------------|
| `name`          |          string |      yes | Must be `mermaid`.                                                                                                                  |
| `inputs`        | array of string |       no | List of mermaid input files (`.mmd`).                                                                                               |
| `output_format` |          string |       no | Output format (default `png`; `png`, `svg`, `pdf`).                                                                                 |
| `output_folder` |          string |       no | Output folder (default `./`).                                                                                                       |
| `options`       | array of string |       no | Additional mermaid options (theme, width, height, backgroundColor, configFile, cssFile, svgId, scale, pdfFit, puppeteerConfigFile). |

### Configuration notes

* The output file is `<output_folder>/<input_stem>.<output_format>`.
* Default image is `intmain/microci_mermaid:latest`; network defaults to `host`.
* `options` are passed verbatim as mermaid CLI arguments.

## Example

```yaml
steps:
  - name: "Generate diagrams via mermaid scripts"
    description: "Description of this step"
    plugin:
      name: mermaid
      output_folder: doc/images/
      output_format: pdf           # png, svg, pdf
      inputs:
        - file1.mmd
        - file2.mmd
        - file3.mmd
      options:
        - --theme default
        - --width 800
        - --height 600
```

## Notes

* Each input file is rendered separately.
