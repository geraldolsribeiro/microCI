# ⚙️ Bash plugin

## Overview

The **microCI** `bash` plugin runs custom shell commands inside a Docker container.
Use it when a step needs shell commands and you want the execution environment to stay explicit and reproducible.

## Features

* **Reproducible execution** — the same shell step runs in a controlled container on local machines, CI servers, and deployment systems.
* **Isolated environment** — toolchains and dependencies live in the container, not on the host.
* **Portability** — no host-specific runner or setup is required.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `bash` plugin under `plugin`.

### Specific configuration

| Field     | Description                                                                                                                         |
| --------- | ----------------------------------------------------------------------------------------------------------------------------------- |
| `name`    | string, required. Must be `bash`.                                                                                                   |
| `bash`    | string, conditional. Commands executed with `/bin/bash`. Alternative `sh` (`/bin/sh`) instead of this key.                          |
| `sh`      | string, conditional. Commands executed with `/bin/sh`. Use when the image lacks `/bin/bash`. One of `bash` or `sh` must be present. |
| `options` | array of string, optional. Extra options for the shell itself, passed to the shell invocation before `-c` (e.g. `-e` exit on first error, `-x` trace commands). Any sequence of strings. |

### Configuration notes

* Use `sh` instead of `bash` for minimalist or `/bin/sh`-only images.
* Blank lines and lines starting with `#` are ignored in the command script.
* All commands run inside `/microci_workspace` after `cd` is applied.

## Example

```yaml
steps:
  - name: "Run shell commands"
    description: "Execute commands in a container."
    docker: "debian:stable-slim"  # global default image; no plugin default
    network: none                 # default network for this plugin
    envs:
      MY_VAR: "value"             # example environment variable
    plugin:
      name: bash
      bash: |
        echo 'hello from microCI'
```

With extra shell options (they configure `bash` itself, not the `echo` command):

```yaml
steps:
  - name: "Run shell commands with options"
    plugin:
      name: bash
      bash: |
        echo 'hello from microCI'
      options:          # shell options, e.g. bash -e -x
        - "-e"          # exit on first error
        - "-x"          # trace each command
```

## Notes

* `options` arguments are appended verbatim after the shell name (`/bin/bash` or `/bin/sh`) and before `-c` in the generated script: `bash -e -x -c "cd ... && ..."`.
* `unsafe` (299) is the host-execution counterpart; see that page.

--8<-- "docs/snippets/common-fields.md"
