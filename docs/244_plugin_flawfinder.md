# 🔍 flawfinder plugin

## Overview

The **microCI** `flawfinder` plugin runs security-focused source analysis.
Use it when you want a portable security scan that runs as one step in the same pipeline definition.

## Features

* **Security scan** — `flawfinder` with `--minlevel 1 --context --omittime --quiet --html`.
* **Report** — HTML report written to `auditing/flawfinder.html`.

## Setup and configuration
 
Add a pipeline step in `.microCI.yml` and configure the `flawfinder` plugin under `plugin`.

### Specific configuration

|          |                                                                                                       |
| -------- | ----------------------------------------------------------------------------------------------------- |
| `name`   | string; required. Must be `flawfinder`.                                                               |
| `source` | array of string; optional. List of source files/globs to analyze (e.g. `src/*.cpp`, `include/*.hpp`). |

### Configuration notes

* Each source pattern is expanded into the `FILELIST` array before rendering.
* Default image is `intmain/microci_flawfinder:latest`.

## Example

```yaml
steps:
  - name: "SAST with flawfinder"
    description: "Statically analyzes the source code with the flawfinder tool"
    docker: "intmain/microci_flawfinder:latest"  # default image for this plugin
    network: none                                # default network for this plugin
    envs:
      MY_VAR: "value"                            # example environment variable
    plugin:
      name: "flawfinder"
      source:
        - "src/*.cpp"
        - "test/*.cpp"
        - "include/*.hpp"
```

## Notes

* Report output is `auditing/flawfinder.html` inside the workspace.

--8<-- "docs/snippets/common-fields.md"
