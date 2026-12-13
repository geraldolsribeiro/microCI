# Overall documentation checklist

These pages are the overall (non-plugin) documentation. Keep them consistent with the plugin pages.

| Page | What to check |
|------|----------------|
| `docs/index.md` | Plugin list matches `docs/` plugin pages and `new/` templates; links resolve; overall narrative consistent with plugin features |
| `docs/110_install.md` / `111_quick_start.md` | Install/quick-start steps reference current CLI flags (`-T`, `-l`, `-i`, `-O`, `-N`, `-n`, `-A`) and current defaults (`debian:stable-slim`) |
| `docs/113_environment_variables.md` | Format table (`VAR=VALUE`, `VAR: VALUE`), `.env`/`.env.yml`/`$HOME/.microCI.env`, and that secrets are never hardcoded |
| `docs/120_help.md` | Mirrors `microCI --help` — refresh from the binary, not by hand |
| `docs/121_activity_diagram.md` | Activity diagram output (`microCI -A`) is documented |
| `docs/integrations/150_github.md` / `151_gitlab.md` | Pipeline sources documented correctly for GitHub/GitLab |
| `docs/integrations/155/156/157_server_configuration_*.md` | Registry/minio server configuration consistent |
| `docs/999_pip.md` | pip/skill install instructions match the README |

Rules

- Every new/changed plugin must be listed in `index.md` and have a page.
- Env-var docs must mention `${VAR}` referencing in steps.
- Do not duplicate the common-fields snippet into these overall pages; point to it if the
  reader needs the common set.
