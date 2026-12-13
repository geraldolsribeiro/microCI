# 🔍 clang-tidy plugin

## Overview

The **microCI** `clang-tidy` plugin runs static analysis on C++ code as part of a pipeline.
Use it when you want code quality checks to travel with the same pipeline definition across machines and environments.

## Features

* **Static analysis** — `clang-tidy` checks the sources in the workspace.
* **Fix mode** — `fix: true` enables `--fix --fix-errors`.
* **Report** — results are written to `auditing/clang-tidy/clang-tidy.log`.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `clang-tidy` plugin under `plugin`.

### Specific configuration

|                  |                                                                                            |
| ---------------- | ------------------------------------------------------------------------------------------ |
| `name`           | string; required. Must be `clang-tidy`.                                                    |
| `checks`         | array of string; optional. List of checks (default `'-*,cppcoreguidelines-*'` when empty). |
| `fix`            | bool; optional. Enable `--fix --fix-errors` (default `false`).                             |
| `options`        | array of string; optional. Extra clang-tidy options passed after `--` (e.g. `-std=c++11`). |
| `include`        | array of string; optional. `-I` include dirs (e.g. `include/`).                            |
| `system_include` | array of string; optional. `-isystem` system include dirs (e.g. `/usr/local/include`).     |
| `source`         | array of string; optional. Files/globs to analyze (e.g. `src/*.cpp`, `test/*.cpp`).        |

### Configuration notes

* `source` entries use glob patterns expanded via `compgen`-style matching.
* `include` and `options` are passed after `--`; `system_include` uses `-isystem`.
* Default image is `intmain/microci_cpp_compiler:latest`; network defaults to `none` (use `bridge` for online check lists).

## Example

```yaml
steps:
  - name: "Create C++ code verification report - clang-tidy"
    description: "Check C++ code and generate HTML report"
    docker: "intmain/microci_cpp_compiler:latest"  # default image for this plugin
    network: none                                  # default network for this plugin
    envs:
      MY_VAR: "value"                              # example environment variable
    plugin:
      name: "clang-tidy"
      checks:
        - "-*"
        - "cppcoreguidelines-*"
      fix: true
      options:
        - "-std=c++11"
      include:
        - "include/"
      system_include:
        - "/usr/local/include"
      source:
        - "src/*.cpp"
        - "test/*.cpp"
```

## Notes

* Report is written to `auditing/clang-tidy/clang-tidy.log` (date is logged at the top).

--8<-- "docs/snippets/common-fields.md"
