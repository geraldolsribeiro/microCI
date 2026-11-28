## ⚙️ Common configuration

All microCI steps share the same set of common fields.
These are **not plugin-specific**: they apply to every plugin and are
documented once in the shared snippet (`snippets/common-fields.md`) so each
plugin page stays focused on its own parameters.

<div align="center" markdown="1">

![Plugin common](images/microci-plugin_common.svg)

</div>

## Structure

```yaml
---
docker: "debian:stable-slim"    # optional global default image for all steps
envs:                           # optional global env vars (map)
  GLOBAL_VAR: "value"
steps:                          # required; a list of steps
  - name: "Step title"          # required; unique-ish human label
    description: "..."          # optional
    plugin:                     # required
      name: <plugin>            # required; exact plugin id string
      # ... plugin-specific fields (read the plugin page!)
```

## Step-level common fields

| Field         | Type                                  | Default                                  | Notes                                                                                                                      |
|---------------|---------------------------------------|------------------------------------------|----------------------------------------------------------------------------------------------------------------------------|
| `name`        | string                                | — (required)                             | shown by `microCI -l`, used in logs                                                                                        |
| `description` | string                                | —                                        | free text, stored in the observability db                                                                                  |
| `docker`      | string                                | global `docker:` or `debian:stable-slim` | image used for the step container                                                                                          |
| `network`     | `none` \| `bridge` \| `host`          | `none`                                   | `bridge`/`host` when the step needs network (fetch, apt, git push)                                                         |
| `run_as`      | `root` \| `user`                      | `user` in templates                      | user id inside the container                                                                                               |
| `uid` / `gid` | string                                | host `$(id -u)` / `$(id -g)`             | custom ownership for outputs                                                                                               |
| `envs`        | map                                   | —                                        | values may reference `${VAR}` from `.env`, `.env.yml` or `$HOME/.microCI.env`                                              |
| `volumes`     | list of `{source, destination, mode}` | —                                        | `mode: rw` (or ro); host paths mounted in the container                                                                    |
| `devices`     | list of strings                       | —                                        | e.g. `"/dev/dri/"`; passed to docker                                                                                       |
| `privileged`  | bool                                  | `false`                                  | needed for picotool USB access                                                                                             |
| `ssh`         | map `{copy_from, copy_to, format}`    | —                                        | inject SSH keys; `format: "id_ed25519"` etc.; with only `format`, the key is mounted from the default location for git ops |
| `only`        | string tag                            | —                                        | step runs ONLY via `microCI -O <tag>`; otherwise skipped in normal runs                                                    |

## Workspace

The workspace inside the container is `/microci_workspace` (the repo root is mounted there).
The generated script is plain Bash: `microCI | bash`.

## Secrets and environment files

Secrets (tokens, credentials for minio/jfrog/git) are never hardcoded in `.microCI.yml`.
They live in environment files, referenced as `"${VAR}"`:

| File                      | Format       |
|---------------------------|--------------|
| `$HOME/.microCI.env`      | `VAR=VALUE`  |
| `.env` (project root)     | `VAR=VALUE`  |
| `.env.yml` (project root) | `VAR: VALUE` |

## `unsafe` plugin exception

The `unsafe` plugin runs commands directly on the host and **rejects** these step fields:
`docker`, `network`, `volumes`, `run_as`, `devices`, `ssh`.
