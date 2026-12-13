# 🐹 Golang development

## Overview

The **microCI** `golang` plugin runs Go build, test, and tooling commands
inside a Docker container. The default image is the official `golang:latest`,
so no custom image is required.

## Features

* **Go compilation** — build packages and binaries with `go build`. Use case: compile Go projects inside a reproducible container.
* **Testing** — run unit and integration tests with `go test`. Use case: validate code in CI without installing Go on the host.
* **Static analysis** — `go vet`, `gofmt`, and any other Go tooling available in the image.
* **Module management** — `go mod tidy`, `go mod verify`, and dependency workflows.

## Setup and configuration

Configure a step in `.microCI.yml`:

|           |                                                                                        |
| --------- | -------------------------------------------------------------------------------------- |
| `name`    | string; required. `golang`.                                                            |
| `bash`    | string; conditional. Shell commands inside the container. Alternative: `sh`.           |
| `docker`  | string; optional. Docker image. Defaults to `golang:latest`.                           |
| `volumes` | list; optional. Host paths to mount into the container.                                |
| `envs`    | map; optional. Environment variables for the container. Override predefined vars here. |
| `run_as`  | string; optional. User to run the container as (e.g. `$(id -u):$(id -g)`).             |
| `network` | string; optional. Docker network. Defaults to `none`.                                  |

## Example

```yaml
steps:
  - name: "Build Golang application"
    description: "Description of this step"
    docker: "golang:latest"       # default image for this plugin
    network: none                 # default network for this plugin
    envs:
      GOPATH: "/tmp/gopath"       # default environment variable
      GOCACHE: "/tmp/gocache"     # default environment variable
      HOME: "/tmp"                # default environment variable
      # PATH is also extended by default with $GOPATH/bin
    plugin:
      name: golang
      bash: |
        go build -o prog .

  - name: "Test and vet"
    docker: "golang:1.24"    # example of pinning a specific image version
    plugin:
      name: golang
      bash: |
        go vet ./...
        go test ./... -v
```

## Notes

* Commands run in `/microci_workspace` (the mounted repository) via `/bin/bash`.
* Lines starting with `#` in the `bash` block are ignored.
* `GOPATH=/tmp/gopath`, `GOCACHE=/tmp/gocache`, `HOME=/tmp` and `PATH`
  (prefixed with `/tmp/gopath/bin`) are predefined so the go toolchain and
  third-party tools work even when the step runs as a non-root user (the
  image defaults are not writable in that case). This enables
  `go install github.com/kisielk/errcheck@latest` followed by `errcheck ./...`
  without extra configuration. Override any of them with the `envs` key.
* `errcheck` exits with 0 when no silently ignored errors are found and with
  a non-zero status otherwise. That failure is intentional: it means the code
  has unchecked error returns and the pipeline **should** fail until they are
  handled.
* By default the container runs with `--network none`; set `network` if the
  step needs to download modules.

--8<-- "docs/snippets/common-fields.md"
