# 🔍 doxygen plugin

## Overview

The **microCI** `doxygen` plugin generates API documentation from source comments.
Use it when documentation should be produced as part of the same portable pipeline that builds and checks the code.

## Features

* **Source-comment extraction** — doxygen reads source comments to produce the API documentation.
* **Configurable output** — `output_dir` and `doxyfile` are configurable; the Doxyfile is generated/updated automatically when missing.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `doxygen` plugin under `plugin`.

### Specific configuration

|                   |                                                         |
| ----------------- | ------------------------------------------------------- |
| `name`            | string; required. Must be `doxygen`.                    |
| `doxyfile`        | string; optional. Doxyfile path (default `./Doxyfile`). |
| `output_dir`      | string; optional. Output directory (default `doxygen`). |
| `html.header`     | string; optional. Optional HTML header file.            |
| `html.footer`     | string; optional. Optional HTML footer file.            |
| `html.stylesheet` | string; optional. Optional HTML stylesheet file.        |

### Configuration notes

* If the Doxyfile does not exist, one is generated with `doxygen -g` before the `doxygen -u` update.
* The generated output path is `<OUTPUT_DIRECTORY>` inside the workspace; the `doxygen.log` file is trimmed of workspace prefix.
* `html.header`, `html.footer` and `html.stylesheet` are stored in the data template. They are not wired into the generated script — review the parser (`DoxygenPluginStepParser.cpp`) before relying on them.

## Example

```yaml
steps:
  - name: "Build documentation with doxygen"
    description: "Build documentation with doxygen"
    docker: "intmain/microci_doxygen"   # default image set by the doxygen template
    network: none                       # default network for this plugin
    envs:
      MY_VAR: "value"                   # example environment variable
    plugin:
      name: doxygen
      doxyfile: ./Doxyfile
      output_dir: doxygen
```

## Notes

* The generated documentation lives in the configured `output_dir`.

--8<-- "docs/snippets/common-fields.md"
