# 🎨 clang-format plugin

## Overview

The **microCI** `clang-format` plugin formats C++ source files as part of a pipeline.
Use it to keep style consistent while preserving the same portable pipeline definition across environments.

## Features

* **Glob-driven formatting** — formats files matched by `source` patterns in the workspace.
* **Inline formatting** — `clang-format -i` rewrites files in place; errors are tolerated.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `clang-format` plugin under `plugin`.

### Specific configuration

| Field    | Description                                                                                               |
| -------- | --------------------------------------------------------------------------------------------------------- |
| `name`   | string, required. Must be `clang-format`.                                                                 |
| `source` | array of string, optional. Files/globs to be formatted (e.g. `src/*.cpp`, `test/*.cpp`, `include/*.hpp`). |

### Configuration notes

* Each source pattern is expanded with `compgen -G` before formatting.
* Uses clang-format's `-i` flag (in-place rewrite).
* Default image is `intmain/microci_cpp_compiler:latest`.
* Configure the style with a `.clang-format` file in the workspace — see the `clang-format_config` page.

## Example

```yaml
steps:
  - name: "Format C++ code with clang-format"
    description: "Standardizes code formatting using rules"
    docker: "intmain/microci_cpp_compiler:latest"  # default image for this plugin
    network: none                                  # default network for this plugin
    envs:
      MY_VAR: "value"                              # example environment variable
    plugin:
      name: "clang-format"
      source:
        - "src/*.cpp"
        - "test/*.cpp"
        - "include/*.hpp"
```

## Notes

* Files are rewritten in place; failures are printed as `clang-format error`.
* The generated step checks the workspace for a `.clang-format` (or `_clang-format`)
  config file first; when none is found it prints a warning and formatting falls
  back to the clang-format default style.

--8<-- "docs/snippets/common-fields.md"
