# 📄 template plugin

## Overview

The **microCI** `template` plugin generates output files from a `tera` template.
Use it when content must be rendered from structured data as part of the same portable workflow.

## Features

* **Template rendering** — `tera` CLI renders a template against structured data.
* **Multi-item render** — each item is `[ data_file, template, output ]`.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `template` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter |                                   Type | Required | Description           |
|-----------|---------------------------------------:|---------:|-----------------------|
| `name`    |                                 string |      yes | Must be `template`.   |
| `items`   | array of [data_file, template, output] |      yes | List of render items. |

### Configuration notes

* `RUST_BACKTRACE=full` is injected as an environment variable.
* Default image is `chevdor/tera:latest`.
* Each item is rendered as `tera --template <template> <data_file> > <output>`.

## Example

```yaml
steps:
  - name: "Generate files"
    description: "Generate output from template"
    plugin:
      name: "template"
      items:
        - [ 'data/basic.json', 'templates/basic.tera', 'output/basic_01.html' ]
        - [ 'data/basic.toml', 'templates/basic.tera', 'output/basic_02.html' ]
        - [ 'data/basic.yaml', 'templates/basic.tera', 'output/basic_03.html' ]
```

## Notes

* The `--out` flag is not supported; output is written via `>` redirection.
