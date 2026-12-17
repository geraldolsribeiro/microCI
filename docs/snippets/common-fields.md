### ⚙️ Common configuration

All microCI steps share the same set of common fields. These are **not plugin-specific**: they apply
to every plugin and are documented once in the shared snippet so each plugin page stays focused on its own parameters.

#### Structure

```yaml
---
docker: "debian:stable-slim"    # optional global default image for all steps
envs:                           # optional global env vars (map)
steps:                          # required; a list of steps
  - name: "Step title"          # required; unique-ish human label
    description: "..."          # optional
    plugin:                     # required
      name: <plugin>            # required; exact plugin id string
      # ... plugin-specific fields (read the plugin page!)
```

#### Step-level common fields

| Field         | Description                                                                                                           |
| ------------- | ----------------------------------------------------------------                                                      |
| `name`        | required. Step name shown by `microCI -l`, used in logs                                                               |
| `description` | optional. Step description                                                                                            |
| `docker`      | optional. Docker image used by the step.                                                                              |
| `network`     | optional. Network visibility. `none` \| `bridge` \| `host`; default `none`.                                           |
| `run_as`      | optional. User id inside the container. `root` \| `user`; default `user`.                                             |
| `uid` / `gid` | optional. Custom ownership for outputs. Default host `$(id -u)` / `$(id -g)`.                                         |
| `envs`        | optional. Environment variables. Values may reference `${VAR}` from files: `.env`, `.env.yml` or `$HOME/.microCI.env` |
| `volumes`     | optional. List of `{source, destination, mode}`. Host paths mounted in the container. `mode:` shall be `rw` or `ro`.  |
| `devices`     | optional. List of devices exposed to the container; e.g. `/dev/dri/`                                                  |
| `privileged`  | optional. Privileged mode; default `false`.                                                                           |
| `ssh`         | optional. Inject SSH key to container. `{copy_from, copy_to, format}`.                                                |
| `only`        | optional. Step runs ONLY via `microCI -O <tag>`; otherwise skipped in normal runs                                     |

#### Workspace

The workspace inside the container is `/microci_workspace` (the repo root is mounted there).
The generated script is plain Bash: `microCI | bash`.

#### Secrets and environment files

Secrets (tokens, credentials for minio/jfrog/git) are never hardcoded in `.microCI.yml`.
They live in environment files, referenced as `"${VAR}"`:

| File                       | Format        |
| -------------------------- | ------------- |
| `$HOME/.microCI.env`       | `VAR=VALUE`   |
| `.env` (project root)      | `VAR=VALUE`   |
| `.env.yml` (project root)  | `VAR: VALUE`  |

#### `unsafe` plugin exception

The `unsafe` plugin runs commands directly on the host and **rejects** these step fields:
`docker`, `network`, `volumes`, `run_as`, `devices`, `ssh`.
