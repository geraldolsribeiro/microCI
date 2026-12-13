# 📦 jfrog plugin

## Overview

The **microCI** `jfrog` plugin interacts with artifact repositories from a pipeline.
Use it when a pipeline needs to upload, download, or manage artifacts without leaving the same YAML-defined workflow.

## Features

* **Artifact upload/download** — CLI commands from `jfrog-cli` invoked inside the container.
* **Token-based auth** — `JFROG_ACCESS_TOKEN` and `JFROG_URL` injected from the environment files.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `jfrog` plugin under `plugin`.

### Specific configuration

| Field  | Description                                                                                                    |
| ------ | -------------------------------------------------------------------------------------------------------------- |
| `name` | string, required. Must be `jfrog`.                                                                             |
| `bash` | string, conditional. Commands executed (`/bin/bash`). Alternative `sh`. One of `bash` or `sh` must be present. |
| `sh`   | string, conditional. Commands executed (`/bin/sh`).                                                            |

### Configuration notes

* `JFROG_ACCESS_TOKEN` and `JFROG_URL` are **required** environment variables (see `.env` / `.env.yml` / `$HOME/.microCI.env`).
* Each command receives `--url=$JFROG_URL --access-token=$JFROG_ACCESS_TOKEN` appended.
* Default image is `releases-docker.jfrog.io/jfrog/jfrog-cli-full-v2-jf`; network is `host`.
* See [jfrog CLI docs](https://jfrog.com/help/r/jfrog-applications-and-cli-documentation/jfrog-cli) for the `jf` command surface.

## Example

```yaml
steps:
  - name: "Save artifact to jfrog artifact"
    description: "Description of this step"
    # default image for this plugin
    docker: "releases-docker.jfrog.io/jfrog/jfrog-cli-full-v2-jf"
    network: host                             # jfrog steps always use the host network
    envs:
      HOME: "/tmp"                            # the jfrog CLI needs a writable HOME
      JFROG_ACCESS_TOKEN: "${JFROG_ACCESS_TOKEN}"   # required; from env files
      JFROG_URL: "${JFROG_URL}"                     # required; from env files
    plugin:
      name: jfrog
      bash: |
        # Copy files from workspace to the repository
        jf rt upload list.txt test-artifacts/folder/list.txt
```

## Notes

* `envs` must include `JFROG_ACCESS_TOKEN` and `JFROG_URL` (or reference them in `envs`).

--8<-- "docs/snippets/common-fields.md"
