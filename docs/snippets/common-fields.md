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
| `if`          | optional. Runtime guard; when false the step prints `SKIP (if condition not met)` and the pipeline continues          |

#### Conditional steps (`if`)

The `if:` property evaluates at runtime: when the condition is false the step is
recorded as **skipped** (same JSON status as `plugin.name: skip`) and the pipeline
continues with the next step. `plugin.name: skip` disables a step statically;
`if:` guards it conditionally.

`if:` accepts two styles:

1. **Context expressions** — when the value contains `env.`, `git.`, `==`, `!=`,
   `&&`, `||` or starts with `!`, microCI translates it into a shell test:
   - `env.NAME` reads the environment variable `NAME`
   - `git.branch`, `git.commitSha`, `git.origin`, `git.commitMsg`
   - `'single'` / `"double"` quoted literals, `==`, `!=`, `&&`, `||`, leading `!`
   - parentheses are not supported; unbalanced quotes are rejected
2. **Raw shell** — anything else is passed verbatim, so you write the full
   shell condition yourself.

```yaml
steps:
  # 1. Only in a specific branch
  - name: "Publish docs on main only"
    if: git.branch == 'main'
    plugin: {name: mkdocs-material}

  # 2. Env var defined and matching an expected value
  - name: "Deploy to production"
    if: env.DEPLOY_TARGET == 'production' && env.DEPLOY_TOKEN != ''
    plugin: {name: git-deploy}

  # 3. Nightly/scheduled runs (the CI system sets the variable)
  - name: "Nightly full build"
    if: env.NIGHTLY == 'true'
    plugin: {name: golang}

  # 4. Never publish a '[skip ci]' commit
  - name: "Announce release"
    if: git.commitMsg != '[skip ci] announce'
    plugin: {name: bash}

  # 5. Only on a specific hostname (dedicated build agent)
  - name: "Flash device"
    if: '[ "$(hostname)" = "build-agent-01" ]'
    plugin: {name: bash}

  # 6. Only if a file exists
  - name: "Package artifacts"
    if: '[ -f dist/release.tar.zst ]'
    plugin: {name: bash}
```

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
