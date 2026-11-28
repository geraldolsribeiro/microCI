# 🚢 git_publish plugin

## Overview

The **microCI** `git_publish` plugin copies generated files into another Git repository and commits the result.
Use it when a pipeline produces deployable output that should become the contents of a separate repository, such as a docs site or a published frontend.

## Features

* **Publish output** — the generated files are copied into a target git repository and pushed.
* **Branch support** — the target repository branch is configurable (default `main`).

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `git_publish` plugin under `plugin`.

### Common configuration

--8<-- "docs/snippets/common-fields.md"

### Specific configuration

| Parameter      |   Type | Required | Description                                                                      |
|----------------|-------:|---------:|----------------------------------------------------------------------------------|
| `name`         | string |      yes | Must be `git_publish`.                                                           |
| `git_url`      | string |      yes | URL of the target repository (e.g. `git@seuservidor.com.br:awesome_deploy.git`). |
| `branch`       | string |       no | Branch to clone and push (default `main`, e.g. `gh-pages`).                      |
| `copy_from`    | string |       no | Folder containing the files to copy (default `site`).                            |
| `copy_to`      | string |       no | Destination folder inside the container (default `/tmp/microci_deploy`).         |
| `clean_before` |   bool |       no | Remove all tracked files before copying the new ones (default `true`).           |

### Configuration notes

* Requires `ssh` (`copy_from`, `copy_to`, `format: id_ed25519`) for SSH-based repository access.
* The step runs with `run_as: root` and `network: host` by default; image `bitnamilegacy/git:latest`.
* Set `clean_before` to false to keep existing repository files.

## Example

```yaml
steps:
  - name: "Publish to another Git repository"
    ssh:
      format: "id_ed25519"
      copy_from: "${HOME}/.ssh"
    plugin:
      name: "git_publish"
      git_url: "git@your-server.com:awesome_deploy.git"
      branch: "gh-pages"
      copy_from: "site"
      copy_to: "/tmp/microci_deploy"
      clean_before: true
```

## Notes

* Works well for generated sites and release artifacts.
* Keeps publishing logic inside the same pipeline definition.
