# 🧪 cpp plugin

## Overview

The `cpp` plugin runs C or C++ build commands from a **microCI** step.
It is useful when you want a lightweight, explicit pipeline that compiles sources directly with GCC or Clang, or delegates to a build system such as `make`.

## Features

* **Direct compiler execution** — run `gcc`, `g++`, `clang-22`, or `clang++-22` commands exactly as you would on a shell.
* **Build-system integration** — use the same step to call `make` or other build tools.
* **Portable pipeline step** — the build logic lives in `.microCI.yml`, so the same step runs locally or in CI with the same behavior.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `cpp` plugin under `plugin`.

### Specific configuration

| Field  | Description                                                                                               |
| ------ | --------------------------------------------------------------------------------------------------------- |
| `name` | string, required. Must be `cpp`.                                                                          |
| `bash` | string, conditional. Shell script (`/bin/bash`). Alternative `sh`. One of `bash` or `sh` must be present. |
| `sh`   | string, conditional. Shell script (`/bin/sh`).                                                            |

### Configuration notes

* Blank lines and lines starting with `#` are ignored in the command script.
* All commands run inside `/microci_workspace`.
* Default image is `intmain/microci_cpp_compiler:latest`.
* `GCC_COLORS=always` is injected automatically so compiler diagnostics keep
  their colors in piped CI logs; set `GCC_COLORS` in the step `envs` to
  override it.

## Example

```yaml
steps:
  - name: "Build C++ application using GCC"
    description: "Description of this step"
    docker: "intmain/microci_cpp_compiler:latest"  # default image for this plugin
    network: none                                  # default network for this plugin
    envs:
      MY_VAR: "value"                              # example environment variable
    plugin:
      name: cpp
      bash: |
        g++ prog.cpp -o prog_cpp
```

Build a C application (or via Clang):

```yaml
steps:
  - name: "Build C application using GCC"
    plugin:
      name: cpp
      bash: |
        gcc prog.c -o prog_c
```

## Notes

* Use `gcc` for C sources and `g++` for C++ sources.
* Use `clang-22` and `clang++-22` to validate against Clang.
* For a full project build, combine `cpp` with your preferred build system inside `plugin.bash`.

--8<-- "docs/snippets/common-fields.md"
