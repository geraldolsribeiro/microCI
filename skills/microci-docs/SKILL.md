---
name: microci-docs
description: Create and edit microCI documentation (docs/ markdown) and canonical step templates (new/*.yml). Each plugin page contains a reusable "Common configuration" section (shared via mkdocs snippets) and a "Specific configuration" section. Covers plugin docs, overall microCI docs (index, quick start, env vars, CLI help, install, activity diagram), and the template sync. Use for any task involving plugin documentation, microCI docs pages, snippets, or new/*.yml template comments.
---

# microCI Documentation Skill

Skill for writing **microCI documentation** (`docs/`) and the **canonical step templates**
(`new/*.yml`). The documentation is rendered by **mkdocs** (theme `material`, `mkdocs.yml`,
`pymdownx.snippets` enabled).

## Critical rules (anti-guessing)

1. **Never invent plugin parameters.** A field is valid only if it is documented in the synced
   plugin docs (`docs/<NNN>_plugin_<name>.md`) or present in the canonical template
   (`new/<plugin>.yml` and the plugin's step parser in `src/`). If the doc and template disagree,
   prefer the template and mention the gap to the user.
2. **Common section is shared, not repeated per page.** Every plugin page includes the
   reusable common-configuration snippet:
   ```
   --8<-- "docs/snippets/common-fields.md"
   ```
   Do NOT re-write the common fields inline in each plugin page. When the common set changes,
   edit the snippet (`docs/snippets/common-fields.md`) once and re-verify the plugin pages.
3. **Specific section is per plugin.** Each plugin page documents ONLY its own parameters,
   with a 2-column parameter/description table and a runnable example YAML.
4. **Template is the source of truth for keys.** `new/<plugin>.yml` is generated from the source
   code by `microCI --new <plugin>`; its comments are comment guidance. When editing template comments,
   keep the same structure and the vim spell hint at the end (`# vim: spell spelllang=pt,en`).
5. **Whole-file rewrite is forbidden** for existing pages — edit in place (preserve comments,
   order, blank lines). New pages may use the template below.
6. **Validate after every doc change:** `mkdocs build` (or `mkdocs serve`) must succeed;
   `microCI -T -i .microCI.yml` should be re-run for any example YAML touched.

## Page structure (plugin pages, file `docs/<NNN>_plugin_<name>.md`)

```
# <emoji> <Plugin> plugin            # e.g. # ⚙️ Bash plugin

## Overview
## Features / use cases
## Setup & configuration
### Enable the plugin                  # snippet include
--8<-- "docs/snippets/common-fields.md"
### Specific configuration             # plugin-only table (Parameter | Description)
### Configuration notes                # plugin-specific gotchas
## Example                              # runnable yaml block
## Notes                                # limits, platform requirements
```

Also honor the existing page conventions: the first example on a plugin page carries the common
fields (`docker`, `network`, `envs`) with the plugin's real defaults marked as `# default ...`,
and a `# vim: spell spelllang=pt,en`-equivalent title line for plugin pages when they
match the template style.

## Overall docs scope

Keep consistent across: `index.md` (plugin list must match `docs/` and `new/`),
`111_quick_start.md`, `113_environment_variables.md`, `120_help.md`, `121_activity_diagram.md`,
`110_install.md`, `integrations/150_github.md`, `integrations/151_gitlab.md`, `999_pip.md`. See
`references/overall-docs.md` for the checklist.

## Template sync

Canonical templates live in `new/*.yml`. When the plugin signature changes, update the template
comments and the matching `docs/<NNN>_plugin_<name>.md` together — see
`references/template-sync.md`. Do NOT hand-edit generated-from-source semantics without checking
`src/<Plugin>StepParser.cpp` and `MicroCI.cpp` first.

## Steps / checklist for a new plugin page

1. Read `docs/<NNN>_plugin_<name>.md` (or create from the template).
2. Include the common-fields snippet once (never duplicate it inline).
3. Document specific fields from the template + parser (name/type/required).
4. Add a working example YAML consistent with the template.
5. Update `index.md` plugin list if a plugin is new.
6. Run `mkdocs build` and `microCI -T -i .microCI.yml` (if any pipeline is touched).

## Resources

- Repo: https://github.com/geraldolsribeiro/microCI
- Site: https://microci.dev
- Mkdocs config: `mkdocs.yml` (`pymdownx.snippets` enabled)
- Snippet: `docs/snippets/common-fields.md`
