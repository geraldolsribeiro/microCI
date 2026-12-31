# 🐳 Default docker images per plugin

## Overview

Every pipeline step runs inside a docker container. The image used by a step is
resolved in this priority order:

1. The step-level `docker:` key, when present.
2. The plugin default image (table below), when the plugin defines one.
3. The global `docker:` key at the top of `.microCI.yml`.
4. The built-in fallback: `debian:stable-slim`.

The table below lists the default image compiled into each plugin parser
(`src/*PluginStepParser.cpp`).

This reference is also available directly from the terminal:

```
microCI --help default_docker_images
```

> **Note:** the generated script pulls every image the pipeline uses before
> running the steps. The **first** pull of an image can take a few minutes,
> depending on the image size and the network speed; subsequent runs reuse the
> locally cached image (see `MICROCI_DOCKER_PULL_CACHE_HOURS`).

## Plugins with a compiled default image

| Plugin           | Default image                                         |
|------------------|-------------------------------------------------------|
| `asciidoc`       | `intmain/microci_asciidoc:latest`                     |
| `beamer`         | `pandoc/latex:latest`                                 |
| `clang-format`   | `intmain/microci_cpp_compiler:latest`                 |
| `clang-tidy`     | `intmain/microci_cpp_compiler:latest`                 |
| `cpp`            | `intmain/microci_cpp_compiler:latest`                 |
| `cppcheck`       | `intmain/microci_cpp_compiler:latest`                 |
| `docmd`          | `intmain/microci_docmd:0.3`                           |
| `fetch`          | `intmain/microci_git:latest`                                   |
| `flawfinder`     | `intmain/microci_flawfinder:latest`                   |
| `git_publish`    | `intmain/microci_git:latest`                                   |
| `golang`         | `golang:latest`                                       |
| `nodejs`         | `intmain/microci_nodejs:latest`                      |
| `jfrog`          | `releases-docker.jfrog.io/jfrog/jfrog-cli-full-v2-jf` |
| `mermaid`        | `intmain/microci_mermaid:latest`                      |
| `minio`          | `minio/mc:latest`                                     |
| `pandoc`         | `intmain/microci_pandoc:latest`                       |
| `pikchr`         | `intmain/microci_pikchr:latest`                       |
| `plantuml`       | `intmain/microci_plantuml:latest`                     |
| `raspberry_pico` | `intmain/microci_raspberry_pico`                      |
| `sent`           | `intmain/microci_sent:latest`                         |
| `template`       | `chevdor/tera:latest`                                 |
| `vhdl-format`    | `intmain/microci_ghdl:latest`                         |

## Plugins using the global default image

These plugins have no compiled default; they use the global `docker:` key or
the built-in fallback `debian:stable-slim`.

| Plugin     | Default image          |
| ---------- | ---------------------- |
| `bash`     | `debian:stable-slim`   |
| `doxygen`  | `debian:stable-slim`   |
| `skip`     | `debian:stable-slim`   |

## Plugins without a container

| Plugin | Behaviour |
| ------ | --------- |
| `docker_build` | runs on the host; executes `docker build` directly. |
| `git_deploy` | runs on the host; no docker image involved. |
| `unsafe` | runs on the host; docker keys are rejected by the parser. |

## Configuration-based steps (no dedicated parser)

These "plugins" are `bash` steps from the `new/*.yml` templates; the image is
set by the template, not by a parser.

| Plugin            | Default image                                                                                            |
| ----------------- | -------------                                                                                            |
| `npm`             | `node:16` (set in `new/npm.yml`)                                                                         |
| `poppler`         | `intmain/microci_poppler:latest` (set in `new/poppler.yml`)                                              |
| `mkdocs_material` | `intmain/microci_mkdocs_material:0.4` (hardcoded in the parser; the step-level `docker:` key is ignored) |

## Notes

* `raspberry_pico` and `jfrog` images carry no tag, so docker resolves the
  implicit `latest` tag.
* The step-level `docker:` key always wins over the plugin default, except for
  `mkdocs_material`, whose image is fixed.
* The `fetch` and `git_publish` plugins default to `intmain/microci_git:latest`.
  Pipelines that still pin the previous default `bitnamilegacy/git:latest`
  with the step-level `docker:` key keep working: the image is only a default,
  and both git images run the same commands.

--8<-- "docs/snippets/common-fields.md"
