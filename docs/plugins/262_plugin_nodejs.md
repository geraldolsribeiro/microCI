# 🟢 Node.js development

## Overview

The **microCI** `nodejs` plugin runs Node.js command lines inside the
`intmain/microci_nodejs:latest` Docker image. It behaves like the `bash`
plugin while providing a Node.js toolchain for `npm`, `npx`, TypeScript, React
and Vue.js workflows.

## Features

* **Node.js commands** — run `npm`, `npx`, `node` and other shell commands.
* **TypeScript** — the image includes the TypeScript compiler and `npx tsc`.
* **React and Vue.js** — the image includes React, React DOM, Vue and Vue SSR packages.
* **Custom package workflows** — use `network: bridge` for `npm install`, publishing or other downloads.

## Setup and configuration

Configure a step in `.microCI.yml`:

| Field | Description |
| ----- | ----------- |
| `name` | string; required. Step name. |
| `bash` | string; conditional. Shell commands inside the container. Alternative: `sh`. |
| `docker` | string; optional. Defaults to `intmain/microci_nodejs:latest`. |
| `network` | string; optional. Defaults to `none`; use `bridge` for package downloads. |
| `volumes` | list; optional. Host paths to mount into the container. |
| `envs` | map; optional. Override predefined environment variables. |
| `run_as` | string; optional. User to run the container as. |

The plugin predefines `HOME=/tmp`, `npm_config_cache=/tmp/.npm` and
`NODE_PATH=/usr/local/lib/node_modules`; these values can be overridden with
`envs`.

## Example

```yaml
steps:
  - name: "Install dependencies"
    network: bridge
    plugin:
      name: nodejs
      bash: |
        npm install

  - name: "Build and type-check"
    plugin:
      name: nodejs
      bash: |
        npx tsc --noEmit
        npm run build
```

## Notes

* Commands run in `/microci_workspace` through `/bin/bash` or `/bin/sh`.
* Each non-comment line is chained with `&&`, like the `bash` plugin.
* The default network is `none`; enable `bridge` only for steps that need network access.

--8<-- "docs/snippets/common-fields.md"
