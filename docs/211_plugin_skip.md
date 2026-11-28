# ⚙️ Skip plugin

## Overview

The **microCI** `skip` plugin marks a step as intentionally disabled.
Use it when a pipeline is defined in YAML but a step should not execute while keeping the structure intact.

## Features

* **Disable without edit** — keeps the pipeline definition readable while turning execution behavior off.
* **Explicit intent** — the step is named and described as ignored, rather than silently dropped.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and set `plugin.name` to `skip`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter |   Type | Required | Description     |
|-----------|-------:|---------:|-----------------|
| `name`    | string |      yes | Must be `skip`. |

The `skip` plugin takes **no** additional plugin-specific fields. Any extra `plugin` keys are ignored by the parser.

### Configuration notes

* `skip` does nothing in the generated script (only an echo). The surrounding pipeline continues with the next step.
* Use it to disable a step during debugging or to keep an expensive stage readable while it is off.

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
