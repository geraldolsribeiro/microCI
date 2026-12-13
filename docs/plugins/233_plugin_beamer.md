# 📚 beamer plugin

## Overview

The **microCI** `beamer` plugin generates PDF presentations from Markdown sources.
Use it when slide generation should happen inside the same pipeline that produces the rest of the deliverables.

## Features

* **Markdown → beamer PDF** — converts markdown sources into a presentation PDF.
* **Configurable metadata** — language, date, institute, title/subtitle, subject, author, keywords, aspect ratio, slide level.
* **`STR` theme** — optional `theme: STR` embeds the STR outer/color theme with the STR logo.
* **Bibliography support** — optional `natbib` citeproc and `bibliography` file.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `beamer` plugin under `plugin`.

### Specific configuration

| Field             | Description                                                                                  |
| ----------------- | -------------------------------------------------------------------------------------------- |
| `name`            | string, required. Must be `beamer`.                                                          |
| `source`          | array of string, required. List of markdown source files, ordered.                           |
| `output`          | string, optional. Output PDF file (default `output.pdf`).                                    |
| `lang`            | string, optional. Presentation language (default `pt-BR`).                                   |
| `date`            | string, optional. Presentation date (default `April 1, 2023`).                               |
| `institute`       | string, optional. Presentation institute (default `Institution name`).                       |
| `title`           | string, optional. Presentation title (default `Presentation title`).                         |
| `subtitle`        | string, optional. Presentation subtitle (default `Presentation subtitle`).                   |
| `subject`         | string, optional. PDF subject matter information (default `PDF subject matter information`). |
| `slide-level`     | string, optional. Slide-level (default `2`, the `##` level to start a new slide).            |
| `aspectratio`     | string, optional. Aspect ratio (default `169`, e.g. `169` = 16:9).                           |
| `author`          | array of string, optional. List of authors (pdf property).                                   |
| `keywords`        | array of string, optional. List of PDF keywords.                                             |
| `theme`           | string, optional. `default` (default) or `STR`.                                              |
| `natbib`          | bool, optional. Use natbib citeproc (default `false`).                                       |
| `bibliography`    | string, optional. Bibliography reference file (`refs.bib`).                                  |
| `links-as-notes`  | bool, optional. Render links as notes.                                                       |
| `header-includes` | array of string, optional. Package list added to the beamer header.                          |

### Configuration notes

* The `source` list order defines the section order; the `<number>` prefix is meaningful (`00-`, `01-`, ...).
* `theme: STR` writes the STR theme and logo into the generated PDF (requires files to be bundled).
* `header-includes` is passed through a generated `header-includes.yaml` to the pandoc/beamer engine.
* Default image is `pandoc/latex:latest`; workspace defaults to `/data` with network `none`.

## Example

```yaml
steps:
  - name: "Create PDF presentation from Markdown"
    description: "Description of this step"
    docker: "pandoc/latex:latest"  # default image for this plugin
    network: none                  # default network for this plugin
    envs:
      MY_VAR: "value"              # example environment variable
    plugin:
      name: beamer
      output: output_filename.pdf
      source:
        - 00-introduction.md
        - 01-body.md
        - 02-conclusion.md
        - 99-references.md
      lang: en-US
      institute: Your Company Name
      date: April 1, 2023
      title: Presentation Title
      subtitle: Presentation Subtitle
      author:
        - Geraldo Ribeiro
      header-includes:
        - \usepackage{tikz}
```

## Notes

* No extra plugin-specific container image (`pandoc/latex:latest`).

--8<-- "docs/snippets/common-fields.md"
