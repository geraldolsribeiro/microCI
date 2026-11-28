# 🖥️ C++ compiler image

## Overview

The **microCI** `cpp` compiler image provides a general-purpose C/C++ build and analysis environment.
Use it when your pipeline needs GCC, Clang, CMake, Ninja, cppcheck, Doxygen, Python tooling, and an ARM cross-toolchain for Linux targets.

## Features

* **C/C++ compilation** — compile sources with GCC or G++. Use case: build native C and C++ projects inside a reproducible container.
* **Static analysis** — Clang tools and cppcheck. Use case: validate code quality and catch issues early in CI.
* **Documentation generation** — Doxygen API docs alongside build artifacts.
* **Build system support** — CMake or Make, with Ninja available when needed.
* **Cross-compilation tooling** — ARM GNU cross-compilers for Linux targets.

## Setup and configuration

To use the image, configure a step in `.microCI.yml`:

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

`cpp_compiler` is an **image**, not a dedicated step plugin — it is referenced via `docker:` and consumed through the `cpp`/`clang-format`/`cppcheck`/`clang-tidy`/`flawfinder` steps.

| Parameter |   Type |    Required | Description                                            |
|-----------|-------:|------------:|--------------------------------------------------------|
| `docker`  | string |         yes | `intmain/microci_cpp_compiler:latest`.                 |
| `name`    | string |         yes | Usually `cpp` (or a static-analysis plugin).           |
| `bash`    | string | conditional | Shell commands inside the container. Alternative `sh`. |

### Included tools

* GCC and G++
* Clang 22, clang-format, clang-tidy
* cppcheck
* doxygen
* lcov
* cmake and ninja
* Python 3 and pip
* ARM GNU toolchain (`gcc-arm-linux-gnueabi`, `g++-arm-linux-gnueabi`)

## Example

```yaml
steps:
  - name: "Build C++ sources"
    docker: "intmain/microci_cpp_compiler:latest"
    plugin:
      name: cpp
      bash: |
        rm -rf build
        cmake -S . -B build
        cmake --build build
```

## Notes

* The same image is used by the static-analysis steps (see their pages).
