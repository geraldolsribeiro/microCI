# 🖥️ docker_build plugin

## Overview

The **microCI** `docker_build` plugin builds a Docker image locally.
Use it when the pipeline should produce and tag a local image (optionally pushed) as part of the same portable workflow.

## Features

* **Local image build** — `docker build` from a Dockerfile directory.
* **Tag and optional push** — `:latest` tagging and `docker push` for versioned and latest tags.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `docker_build` plugin under `plugin`.

### Specific configuration

|              |                                                                        |
| ------------ | ---------------------------------------------------------------------- |
| `name`       | string; required. Must be `docker_build`.                              |
| `folder`     | string; optional. Folder with the Dockerfile (default `dockerfiles`).  |
| `dockerfile` | string; optional. Dockerfile name (default `Dockerfile`).              |
| `target`     | string; optional. Target image name (default `my_image`).              |
| `version`    | string; optional. Version tag (default `0.1.0`).                       |
| `is_latest`  | bool; optional. Also tag `:latest` (default `false`).                  |
| `push`       | bool; optional. Push versioned (and `:latest`) tags (default `false`). |

### Configuration notes

* The build runs `docker build -t <target>:<version> -f <dockerfile> .` inside `<folder>`.
* `push: true` also runs `docker login` before pushing.
* `is_latest` tags both the versioned and `:latest` targets when `push` is enabled.
* **Note:** `src/main.cpp` currently registers `docker_build` with `DocmdPluginStepParser` instead of `DockerBuildPluginStepParser` (which exists in `src/`). The dedicated parser is the intended behavior; do not commit the template as-is without fixing this.

## Example

```yaml
steps:
  - name: "Build docker image"
    description: "Builds a docker image"
    envs:                        # this plugin runs on the host (no container)
      MY_VAR: "value"            # example environment variable
    plugin:
      name: docker_build
      folder: folder_with_dockerfile
      dockerfile: alternative.Dockerfile
      target: intmain/my_image
      version: 0.1.0
      is_latest: true
      push: false
```

## Notes

* The built image is written on the local registry/docker.

--8<-- "docs/snippets/common-fields.md"
