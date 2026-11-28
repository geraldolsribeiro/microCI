# ⚙️ Unsafe plugin

<div align="center" markdown="1">

![Plugin common](images/microci-plugin_common.svg)

</div>

## Overview

The **microCI** `unsafe` plugin runs custom shell commands **on the host**, not inside a Docker container.
Use it when a step needs shell commands on the host (e.g. for local access to host files or tools).

## Features

* **Host execution** — commands run on the host, not in a container.
* **Restricted field set** — `docker`, `network`, `volumes`, `run_as`, `devices`, `ssh` are rejected.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `unsafe` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

(Note: `unsafe` rejects `docker`, `network`, `volumes`, `run_as`, `devices`, and `ssh` — the restricted set above does **not** apply.)

### Specific configuration

| Parameter |            Type |    Required | Description                                                                               |
|-----------|----------------:|------------:|-------------------------------------------------------------------------------------------|
| `name`    |          string |         yes | Must be `unsafe`.                                                                         |
| `bash`    |          string | conditional | Commands executed (`/bin/bash`). Alternative `sh`. One of `bash` or `sh` must be present. |
| `sh`      |          string | conditional | Commands executed (`/bin/sh`).                                                            |
| `options` | array of string |          no | Extra options appended to the shell invocation.                                           |

### Configuration notes

* No container, no volume mounts, no devices — everything runs on the host.
* `options` is passed verbatim after the shell name.

## Example

```yaml
steps:
  - name: "Run shell commands"
    plugin:
      name: unsafe
      bash: |
        echo 'hello from microCI'
```

## Notes

* Use `unsafe` only when host execution is genuinely required; use `bash` for containers.
