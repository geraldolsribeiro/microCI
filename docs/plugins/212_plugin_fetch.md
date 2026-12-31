# ⚙️ Fetch plugin

## Overview

The **microCI** `fetch` plugin downloads external files and archives into the build workspace.
Use it when a pipeline needs assets that live outside the repository (build dependencies, headers, config files).

## Features

* **Download a single file from a URL** — retrieve raw files directly from HTTP(S) endpoints. Useful for vendoring headers or configuration files.
* **Extract files from a Git archive** — download a repository archive and extract only the required paths. Useful for a small subset of a large repository.
* **Fetch from GitHub repositories** — download source content from GitHub using a branch, tag, or offline archive. Useful for reproducible dependency retrieval.
* **Private repositories** — authenticate with SSH keys or tokens when downloading protected content.
* **SSH Git servers, including gitolite** — fetch from any Git server reachable over SSH, such as `ssh://gitolite/intmain/GrDateTime` where `gitolite` is a Host alias in `~/.ssh/config`; repositories are shallow-fetched locally, so servers without `git-upload-archive` support work too.
* **Offline fallback** — use a local archive when network access is unavailable. Useful for air-gapped or cached builds.
* **Path filtering and globbing** — extract specific files using path patterns such as `include/*.h` or `lib/*.so`.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `fetch` plugin under `plugin`.

### Specific configuration

| Field                      | Description                                                                                                           |
| -------------------------- | --------------------------------------------------------------------------------------------------------------------- |
| `name`                     | string, required. Must be `fetch`.                                                                                    |
| `target`                   | string, optional. Default destination directory for fetched files (default `external/include`); overridable per item. |
| `chown`                    | bool, optional. Default `true`. When `false`, the fetched files keep their original ownership (no `chown` is emitted). |
| `chown_workspace`          | bool, optional. Default `false`. When `true`, the whole workspace path is chowned once instead of each target individually; targets outside the workspace are not covered. Only effective when `chown` is `true`. |
| `items`                    | array, required. List of files or archives to fetch. Each item requires one of `git_archive`, `url` or `github`.      |
| `items[].git_archive`      | string, conditional. Git repository URL to archive and extract (HTTPS, SSH `git@host:path`, or `ssh://host/path`).  |
| `items[].url`              | string, conditional. Direct URL to a single file.                                                                     |
| `items[].github`           | string, conditional. GitHub repository specifier in the form `owner/repo ref`.                                        |
| `items[].target`           | string, optional. Destination directory for the specific item.                                                        |
| `items[].tag`              | string, optional. Tag, branch, commit hash, or `HEAD` for Git archive downloads (default `master`).                   |
| `items[].strip-components` | integer, optional. Removes leading path components from extracted archive entries.                                    |
| `items[].files`            | array, conditional. List of files or glob patterns to extract from an archive.                                        |
| `items[].token`            | string, optional. Authentication token for private repositories.                                                      |
| `items[].offline`          | string, optional. Local archive used as fallback when network access is unavailable.                                  |

### Configuration notes

* Pass the host `~/.ssh` into the step with `ssh.copy_from`: the injected `~/.ssh/config` and `known_hosts` are honored through `GIT_SSH_COMMAND` (`-F /.microCI_ssh/config`), independently of the user running `git` inside the container. Set `ssh.format` when the private key name differs from the default `id_rsa` (e.g. `format: id_ed25519`).
* Alternatively use `ssh.copy_to` to copy `.ssh` to the git user's home inside the container; it must match the user running `git` — the default image runs as root (`HOME=/root`), so `copy_to: "/root/.ssh"` there.
* `git_archive` over SSH works with any Git server (gitolite, GitLab, Gitea, ...): the repository is shallow-fetched and the files are extracted locally, so the server does not need to support `git archive --remote`.
* `ssh://` URLs only need the host as written: the user, IP (and identity) are guessed from the Host block in `~/.ssh/config` (e.g. `Host gitolite` with `User`/`HostName`), so passing `.ssh` into the step (`ssh.copy_from`) is enough to reach gitolite or any unknown domain.
* Use `token` for HTTPS-authenticated access to private repositories.
* Use `offline` to support deterministic or disconnected builds.
* Set `strip-components` when the archive contains nested directories you want to flatten.
* Default image is `intmain/microci_git:latest`; network defaults to `host` and `run_as` to `root`.

## Example

```yaml
steps:
  - name: "Download external files into the project"
    description: "Retrieve build dependencies from external sources."
    docker: "intmain/microci_git:latest"  # default image for this plugin
    network: host                       # default network for this plugin
    envs:
      DISABLE_WELCOME_MESSAGE: "true"   # default environment variable
    ssh:
      copy_from: "${HOME}/.ssh"  # honored via GIT_SSH_COMMAND (-F /.microCI_ssh/config)
      format: id_ed25519         # private key name when it is not id_rsa
    plugin:
      name: "fetch"
      target: include
      items:
        - git_archive: https://github.com/geraldolsribeiro/microCI.git
          target: /tmp/
          tag: master
          strip-components: 1
          files:
            - test/help.txt
        - url: https://raw.githubusercontent.com/adishavit/argh/master/argh.h
          target: /tmp/include
        - git_archive: ssh://gitolite/intmain/Common # gitolite server; host alias from ~/.ssh/config
          target: ./
          files:
            - AGENTS_COMMON.md
        - github: adishavit/argh master
```

## Usage guidance

* Prefer `url` for single-file dependencies.
* Prefer `git_archive` for repositories you need a subset of.
* Prefer `github` for reproducible, branch/tag-locked GitHub content.

## Notes

* Items are fetched sequentially in the same container.

--8<-- "docs/snippets/common-fields.md"
