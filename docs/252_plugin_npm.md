# 📦 npm plugin

## Overview

The **microCI** `npm` plugin runs npm tasks inside a pipeline.
Use it when JavaScript builds, checks, and packaging steps should stay inside the same YAML-defined workflow.

> Note: there is no dedicated step parser for `npm` in `src/` — it is a **template** (see `new/npm.yml`), not a compiled step plugin. Steps are executed in the `node:16` image through the same `bash` mechanism.

## Features

* **JavaScript builds** — `npm install`, `npm run lint --fix`, `npm run build`, etc.
* **Portable step** — same pipeline runs locally or in CI with the same behavior.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `npm` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter |   Type |    Required | Description                                                                               |
|-----------|-------:|------------:|-------------------------------------------------------------------------------------------|
| `name`    | string |         yes | Must be `npm`.                                                                            |
| `bash`    | string | conditional | Commands executed (`/bin/bash`). Alternative `sh`. One of `bash` or `sh` must be present. |
| `sh`      | string | conditional | Commands executed (`/bin/sh`).                                                            |

### Configuration notes

* The recommended default image is `node:16` (set in `new/npm.yml`).
* Steps use the same mechanism as `bash` (container + shell script).

## Example

```yaml
docker: "node:16"
steps:
  - name: "Install dependencies"
    description: "Step description"
    plugin:
      name: npm
      bash: |
        npm install
  - name: "Check code"
    plugin:
      name: npm
      bash: |
        npm run lint --fix
  - name: "Build"
    plugin:
      name: npm
      bash: |
        npm run build
```

## Notes

* See `index.md` for the list of plugins.
