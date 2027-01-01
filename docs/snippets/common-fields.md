### ⚙️ Common configuration

All microCI steps share the same set of common fields. These are **not plugin-specific**: they apply
to every plugin and are documented once in the shared snippet so each plugin page stays focused on its own parameters.

#### Structure

```yaml
---
docker: "debian:stable-slim"    # optional global default image for all steps
envs:                           # optional global env vars (map)
registry:                       # optional; rewrite entire docker image names
  replace:
    "debian:stable-slim": "registry.example.com/mirror/debian:stable-slim"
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
| `name`        | **required**. Step name shown by `microCI -l`, used in logs                                                           |
| `description` | optional. Step description                                                                                            |
| `docker`      | optional. Docker image used by the step.                                                                              |
| `network`     | optional. Network visibility. `none` \| `bridge` \| `host`; default `none`.                                           |
| `run_as`      | optional. User id inside the container. `root` \| `user`; default `user`.                                             |
| `uid` / `gid` | optional. Custom ownership for outputs. Default host `$(id -u)` / `$(id -g)`.                                         |
| `envs`        | optional. Environment variables. Values may reference `${VAR}` from files: `.env`, `.env.yml` or `$HOME/.microCI.env` |
| `volumes`     | optional. List of `{source, destination, mode}`. Host paths mounted in the container. `mode:` shall be `rw` or `ro`.  |
| `devices`     | optional. List of devices exposed to the container; e.g. `/dev/dri/`                                                  |
| `privileged`  | optional. Privileged mode; default `false`.                                                                           |
| `ssh`         | optional. Inject the host `~/.ssh` into the container for SSH-based operations. See [SSH access](#ssh-access).        |
| `only`        | optional. Step runs ONLY via `microCI -O <tag>`; otherwise skipped in normal runs                                     |
| `if`          | optional. Runtime guard; when false the step prints `SKIP (if condition not met)` and the pipeline continues          |

#### SSH access (`ssh:`)

The `ssh` field injects the host `~/.ssh` directory into the container so operations
inside the step can authenticate over SSH (e.g. the `fetch` plugin with `ssh://` URLs,
or `bash` steps that push through SSH).

| Key         | Description                                                                                                                                                                                                                     |
| ----------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `copy_from` | Host directory to inject (usually `${HOME}/.ssh`). With it, `GIT_SSH_COMMAND` uses the injected `config` and `known_hosts` (`-F /.microCI_ssh/config`), so Host aliases, users and IPs resolve exactly as on the host. |
| `copy_to`   | Optional. Copies the injected files to this container directory (e.g. `/root/.ssh`). Use it when a tool ignores `GIT_SSH_COMMAND`; the path must be the SSH directory of the user running the command inside the container. |
| `format`    | Private key file name inside `copy_from`, used by `GIT_SSH_COMMAND`. Default `id_rsa` (e.g. `id_ed25519`).                                                                                                                   |
| `strict_host_checking` | Optional. Default `true`. Set to `false` to add `-o StrictHostKeyChecking=no` to `GIT_SSH_COMMAND`, for ephemeral CI environments where host keys change frequently. Less secure: use it only when appropriate. |

Notes:

* The host needs a `~/.ssh/config` file (microCI checks it at startup); it is where Host
  aliases like `Host gitolite` (with `User`/`HostName`/`IdentityFile`) are defined.
* To fetch `ssh://gitolite/...` style URLs, `copy_from` alone is enough: the alias is
  resolved from the injected `~/.ssh/config` through `GIT_SSH_COMMAND`, independently of
  the user running `git` inside the container.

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
    plugin:
      name: mkdocs-material

  # 2. Env var defined and matching an expected value
  - name: "Deploy to production"
    if: env.DEPLOY_TARGET == 'production' && env.DEPLOY_TOKEN != ''
    plugin:
      name: git-deploy

  # 3. Nightly/scheduled runs (the CI system sets the variable)
  - name: "Nightly full build"
    if: env.NIGHTLY == 'true'
    plugin:
      name: golang

  # 4. Never publish a '[skip ci]' commit
  - name: "Announce release"
    if: git.commitMsg != '[skip ci] announce'
    plugin:
      name: bash

  # 5. Only on a specific hostname (dedicated build agent)
  - name: "Flash device"
    if: '[ "$(hostname)" = "build-agent-01" ]'
    plugin:
      name: bash

  # 6. Only if a file exists
  - name: "Package artifacts"
    if: '[ -f dist/release.tar.zst ]'
    plugin:
      name: bash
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
