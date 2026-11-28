# Plugin documentation template

Use this structure for every plugin page `docs/<NNN>_plugin_<name>.md`.
Replace `<NNN>` (see `docs/` numbering: bash 210, skip 211, fetch 212, git_deploy 220,
git_publish 221, mkdocs_material 230, mkdocs_material_config 231, pandoc 232, beamer 233,
plantuml 234, pikchr 235, docmd 236, doxygen 237, asciidoc 238, clang-format 240, cpp 241,
clang-tidy 242, cppcheck 243, flawfinder 244, jfrog 250, minio 251, npm 252, raspberry_pico 253,
cpp_compiler 254, unsafe 299 — and `new/` templates for plugins without docs).

## Template

```markdown
# <emoji> <Plugin> plugin

<div align="center" markdown="1">

![Plugin common](images/microci-plugin_common.svg)

</div>

## Overview

The **microCI** `<plugin>` plugin <one-sentence description>.
Use it when <the pipeline needs ...>.

## Features

* **<capability>** — <detail; use case>
* ...

## Setup & configuration

Add a pipeline step in `.microCI.yml` and configure the `<plugin>` plugin under `plugin`.

### Common configuration

{{% include "snippets/common-fields.md" %}}

### Specific configuration

| Parameter | Type | Required | Description |
|---|---:|---:|---|
| `steps[].name` | string | yes | Human-readable step name shown in logs. |
| `steps[].plugin.name` | string | yes | Must be `<plugin>`. |
| `steps[].plugin.<specific>` | <type> | no | <description> |

### Configuration notes

* <note 1>
* <note 2>

## Example

```yaml
steps:
  - name: "<step title>"
    description: "<description>"
    plugin:
      name: <plugin>
      <specific-key>: <value>
```

## Notes

* <platform/container requirement>
* <limitation or platform caveat>
```

## Rules

- The `<div>` header is optional; use it only for bash/unsafe-style pages that already have one.
- The snippet is included ONCE. Never copy the common table inline.
- The specific table lists only plugin-specific keys. `name`, `plugin.name` and `docker` may be
  repeated in the table for convenience, but the full common set is carried by the snippet.
- Example YAML must be copy-paste-runnable with the canonical template (`new/<plugin>.yml`).
