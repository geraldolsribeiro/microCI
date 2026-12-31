# ⚙️ Skip plugin

## Overview

The **microCI** `skip` plugin marks a step as intentionally disabled.
Use it when a pipeline is defined in YAML but a step should not execute while keeping the structure intact.

## Features

* **Disable without edit** — keeps the pipeline definition readable while turning execution behavior off.
* **Explicit intent** — the step is named and described as ignored, rather than silently dropped.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and set `plugin.name` to `skip`.

### Specific configuration

|        |                                   |
| ------ | --------------------------------- |
| `name` | string; required. Must be `skip`. |

The `skip` plugin takes **no** additional plugin-specific fields. Any extra `plugin` keys are ignored by the parser.

### Configuration notes

* `skip` does nothing in the generated script (only an echo). The surrounding pipeline continues with the next step.
* Use it to disable a step during debugging or to keep an expensive stage readable while it is off.
* For runtime conditions prefer the step-level `if:` property (see the common fields snippet below); `plugin.name: skip` is only for static, always-off disabling.
* To skip a plugin for a single run without editing the pipeline, use the `-s/--skip-plugin a,b` command-line option with a comma-separated list of plugin names, such as `microCI --skip-plugin cppcheck,doxygen`. The listed plugins' steps become no-ops and their docker images are not pulled.

## Example

```yaml
steps:
  - name: "Ignored step"
    description: "This step should be ignored"
    plugin:
      name: skip
```

## Notes

* No parameters are required.
* The pipeline continues with the next step.

--8<-- "docs/snippets/common-fields.md"
