# 📚 mkdocs_material config

## Overview

The **microCI** `mkdocs_material_config` plugin generates a `mkdocs.yml` configuration file for the MkDocs Material site.
It is a **config template**, not a step plugin: there is no container step and no plugin-specific YAML in `.microCI.yml`. Use it when the pipeline needs a `mkdocs.yml` skeleton before running the `mkdocs_material` plugin.

## Features

* **Site configuration** — `site_name`, `repo_url`, `repo_name`, `edit_uri`, `theme`, `features`, `extra`.
* **Material theme** — `material` theme with palette toggles, `icon`, `logo`, `favicon`, `extra_css`, `markdown_extensions`.
* **Plugins** — `search` (with language) and `mermaid2`.

## Setup and configuration

Generate the skeleton with:

```bash
microCI --new mkdocs_material_config > mkdocs.yml
```

### Common configuration

--8<-- "docs/snippets/common-fields.md"

(Note: this template is not a step plugin — the step-level common fields do **not** apply to `mkdocs.yml` itself. They only apply if the generated site is built by a `mkdocs_material` step, see the [mkdocs_material plugin](230_plugin_mkdocs_material.md).)

### Specific configuration (mkdocs.yml)

| Key                              | Description                                                                                                                                                                                                         |
|----------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `site_name`                      | Site title.                                                                                                                                                                                                         |
| `repo_url`                       | Source repo URL.                                                                                                                                                                                                    |
| `repo_name`                      | Source repo name.                                                                                                                                                                                                   |
| `edit_uri`                       | Edit path relative to `repo_url`.                                                                                                                                                                                   |
| `theme.name`                     | `material` (Material for MkDocs).                                                                                                                                                                                   |
| `theme.#language`                | Language override (optional).                                                                                                                                                                                       |
| `theme.#logo` / `theme.#favicon` | Optional logo/favicon paths.                                                                                                                                                                                        |
| `theme.palette`                  | Light/dark scheme toggles.                                                                                                                                                                                          |
| `theme.icon`                     | `repo` icon (github or gitlab).                                                                                                                                                                                     |
| `features`                       | MkDocs features (e.g. `navigation.instant`).                                                                                                                                                                        |
| `extra.homepage`                 | Homepage URL.                                                                                                                                                                                                       |
| `extra_css`                      | List of CSS files to load.                                                                                                                                                                                          |
| `markdown_extensions`            | Optional list: `admonition`, `def_list`, `attr_list`, `pymdownx.superfences` (mermaid), `pymdownx.tasklist`, `pymdownx.emoji`, `pymdownx.highlight`, `pymdownx.inlinehilite`, `pymdownx.mark`, `pymdownx.snippets`. |
| `plugins`                        | `search` (with `lang`) and `mermaid2`.                                                                                                                                                                              |

## Example

```yaml
site_name: Site name
repo_url: https://github.com/geraldolsribeiro/microCI
repo_name: geraldolsribeiro/microCI
edit_uri: edit/master/docs/
theme:
  name: material
  palette:
    - scheme: default
      toggle:
        icon: material/brightness-7
        name: Switch to dark mode
    - scheme: slate
      toggle:
        icon: material/brightness-4
        name: Switch to light mode
  icon:
    repo: fontawesome/brands/github
features:
  - navigation.instant
extra:
  homepage: http://url-final-do-projeto/
markdown_extensions:
  - admonition
  - pymdownx.snippets
plugins:
  - search:
      lang: pt
  - mermaid2
```

## Notes

* `pymdownx.snippets` enables the common-configuration snippet reused across plugin pages (`docs/snippets/common-fields.md`).
* The `site_name` default is `Site name`; edit to match the project.
