# 📦 minio plugin

## Overview

The **microCI** `minio` plugin interacts with S3-compatible object storage from a pipeline.
Use it when build artifacts, logs, or generated files need to be stored outside the repository in a reproducible way.

## Features

* **S3 operations** — `mc` (MinIO Client) from the container.
* **Authenticated access** — `MICROCI_MINIO_URL`, `MICROCI_MINIO_ACCESS_KEY`, `MICROCI_MINIO_SECRET_KEY` injected from the environment files.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `minio` plugin under `plugin`.

### Specific configuration

| Field  | Description                                                                                                    |
| ------ | -------------------------------------------------------------------------------------------------------------- |
| `name` | string, required. Must be `minio`.                                                                             |
| `bash` | string, conditional. Commands executed (`/bin/bash`). Alternative `sh`. One of `bash` or `sh` must be present. |
| `sh`   | string, conditional. Commands executed (`/bin/sh`).                                                            |

### Configuration notes

* `MICROCI_MINIO_URL`, `MICROCI_MINIO_ACCESS_KEY` and `MICROCI_MINIO_SECRET_KEY` are **required** environment variables.
* The `microci` alias is set via `mc alias set` before the commands run.
* Default image is `minio/mc:latest`; network is `host`.
* See [MinIO Client docs](https://github.com/minio/mc) for the `mc` command surface.

## Example

```yaml
steps:
  - name: "Manage artifacts in bucket"
    description: "Save artifact to MinIO, fetch artifact from MinIO"
    docker: "minio/mc:latest"                 # default image for this plugin
    network: host                             # minio steps always use the host network
    envs:
      HOME: "/tmp"                            # the mc CLI needs a writable HOME
      MICROCI_MINIO_URL: "${MICROCI_MINIO_URL}"                # required; from env files
      MICROCI_MINIO_ACCESS_KEY: "${MICROCI_MINIO_ACCESS_KEY}"  # required; from env files
      MICROCI_MINIO_SECRET_KEY: "${MICROCI_MINIO_SECRET_KEY}"  # required; from env files
    plugin:
      name: minio
      bash: |
        # List files in the bucket
        mc ls microci/bucket_name
        # Copy files from workspace to the bucket
        mc cp Makefile microci/bucket_name/
        # Copy files from the bucket to the workspace
        mc cp microci/bucket_name/image.png .
```

## Notes

* `mc alias set` is applied inside the container before the commands run.

--8<-- "docs/snippets/common-fields.md"
