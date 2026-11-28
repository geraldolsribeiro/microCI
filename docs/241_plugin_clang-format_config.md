# 🎨 clang-format config

## Overview

The **microCI** `clang-format_config` plugin generates a `.clang-format` style configuration for C++ formatting.
It is a **config template**, not a step plugin: there is no container step and no plugin-specific YAML in `.microCI.yml`. Use it when the pipeline needs a `.clang-format` skeleton before running the `clang-format` plugin.

## Features

* **Style skeleton** — Google base style, `TabWidth: 2`, `UseTab: Never`, `ColumnLimit: 120`.
* **Compatible** — the generated file is read by clang-format in the workspace.

## Setup and configuration

Generate the skeleton with:

```bash
microCI --new clang-format_config > .clang-format
```

### Common configuration

--8<-- "docs/snippets/common-fields.md"

(Note: this template is not a step plugin — the step-level common fields do **not** apply to `.clang-format` itself. They only apply if the formatted workspace is processed by a `clang-format` step, see the [clang-format plugin](240_plugin_clang-format.md).)

### Specific configuration (.clang-format)

| Key            | Description |
|----------------|-------------|
| `BasedOnStyle` | `Google`.   |
| `TabWidth`     | `2`.        |
| `UseTab`       | `Never`.    |
| `ColumnLimit`  | `120`.      |

## Example

```yaml
---
BasedOnStyle: Google
TabWidth: '2'
UseTab: Never
ColumnLimit: 120

...
```

## Notes

* The file must be placed in the workspace root so `clang-format` picks it up.
