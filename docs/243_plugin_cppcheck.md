# 🔍 cppcheck plugin

## Overview

The **microCI** `cppcheck` plugin runs static analysis on C++ sources.
Use it to catch defects early while keeping the analysis step portable and repeatable.

## Features

* **C++ static analysis** — `cppcheck` with `--enable=all --inconclusive --xml --xml-version=2`.
* **HTML report** — generated with `cppcheck-htmlreport` into `auditing/cppcheck/`.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `cppcheck` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter  |            Type | Required | Description                                                                                    |
|------------|----------------:|---------:|------------------------------------------------------------------------------------------------|
| `name`     |          string |      yes | Must be `cppcheck`.                                                                            |
| `options`  | array of string |       no | Extra cppcheck options (default `--enable=all`, `--inconclusive`, `--xml`, `--xml-version=2`). |
| `include`  | array of string |       no | `-I` include directories.                                                                      |
| `source`   | array of string |       no | Source folders or filename(s) to check.                                                        |
| `platform` |          string |       no | Platform (default `unix64`).                                                                   |
| `std`      |          string |       no | C++ standard (default `c++11`).                                                                |

### Configuration notes

* The HTML report is written to `auditing/cppcheck/` (`.html` files are removed before the run).
* `options` replaces the default option list when provided.
* Default image is `intmain/microci_cpp_compiler:latest`.

## Example

```yaml
steps:
  - name: "Create C++ code verification report - cppcheck"
    description: "Check C++ code and generate HTML report"
    plugin:
      name: "cppcheck"
      options:
        - "-j 2"
        - "--clang=clang-11"
        - "--bug-hunting"
        - "--std=c++11"
      include:
        - "include"
      source:
        - "src"
        - "test"
      platform: "unix64"
```

## Notes

* `std` controls the `--std=` flag in cppcheck.
