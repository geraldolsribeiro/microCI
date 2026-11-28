# Template sync

`new/<plugin>.yml` files are canonical step templates. They are the "scratch" for a step and
contain comments with documentation.

## What to check before editing a template

1. `src/<Plugin>StepParser.cpp` and `src/MicroCI.cpp` — the source is authoritative for key names,
   defaults, and validation.
2. `docs/<NNN>_plugin_<name>.md` — the page must agree with the template.
3. `microCI --new <plugin>` — the binary output is exactly what the template shows.

## Rules

- Template comments describe the same keys that the page documents. If the doc says a field is
  optional but the template marks it required, flag the mismatch and fix both.
- Preserve template structure: `steps:` with `#{{{` / `#}}}` fences, the `# vim: spell` hint in
  the footer, and comments describing every optional field.
- Templates without matching doc pages (e.g. `mermaid`, `docker_build`, `vhdl-format`, `template`,
  `poppler`, `gitlab-ci`, `mkdocs_material_index.md`) still need a plugin page or an explicit
  "not yet documented" note in the page that covers them.
- When a new plugin is added: template + doc page + `index.md` entry + parser/validation together.
