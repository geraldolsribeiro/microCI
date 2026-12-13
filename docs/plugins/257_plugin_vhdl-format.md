# 🎨 vhdl-format plugin

## Overview

The **microCI** `vhdl-format` plugin formats and beautifies VHDL source code to match a project code style.
Use it when VHDL sources need to be normalized as part of the same portable workflow.

## Features

* **VHDL formatting** — `.emacs_vhdl_formatter`-style Emacs config is written to the workspace and applied.
* **Optional uppercase** — `uppercase: true` adds `vhdl-upper-case-attributes`, `constants`, `enum-values`, `keywords`, `types`.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `vhdl-format` plugin under `plugin`.

### Specific configuration

| Field       | Description                                                                                         |
| ----------- | --------------------------------------------------------------------------------------------------- |
| `name`      | string, required. Must be `vhdl-format`.                                                            |
| `source`    | array of string, optional. Files/globs to format (e.g. `src/a*.vhd`, `src/b*.vhd`).                 |
| `uppercase` | bool, optional. Uppercase attributes, constants, enum values, keywords and types (default `false`). |

### Configuration notes

* The Emacs config is written to `.emacs_vhdl_formatter.lisp` inside the workspace before the formatting run.
* Default image is `intmain/microci_ghdl:latest`; `run_as` defaults to `user`, `network` to `none`.

## Example

```yaml
steps:
  - name: "VHDL source code formatter and beautifier"
    description: "Process source code to make readable or match to a project code style"
    docker: "intmain/microci_ghdl:latest"  # default image for this plugin
    network: none                          # default network for this plugin
    envs:
      MY_VAR: "value"                      # example environment variable
    plugin:
      name: "vhdl-format"
      uppercase: true
      source:
        - "src/a*.vhd"
        - "src/b*.vhd"
        - "src/c*.vhd"
```

## Notes

* Formatting is in-place, via the Emacs config pipeline.

--8<-- "docs/snippets/common-fields.md"
