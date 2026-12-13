# 🚢 git_deploy plugin

## Overview

The **microCI** `git_deploy` plugin checks out a repository into a deployment directory and exposes only the files needed for production.
Use it when the deployment target should receive a clean snapshot of the latest commit without carrying repository history into the published directory.

## Features

* **Clean snapshot** — deployment working tree contains only the latest commit, `.git` file removed after checkout.
* **Separation of history** — repository history lives in `git_dir`, not in the deployed files.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `git_deploy` plugin under `plugin`.

### Specific configuration

| Field       | Description                                                                                           |
| ----------- | ----------------------------------------------------------------------------------------------------- |
| `name`      | string, required. Must be `git_deploy`.                                                               |
| `repo`      | string, required. Repository URL (e.g. `git@gitlab.xyx.com.br:str/app_frontend_deploy.git`).          |
| `git_dir`   | string, required. Location on the server where the local git repository is stored (separate-git-dir). |
| `work_tree` | string, required. Location on the server where files will be deployed.                                |
| `clean`     | bool, optional. Remove tracked files before the checkout (default `true`).                            |

### Configuration notes

* The initial clone uses `--separate-git-dir` so the deployment tree is not coupled to the repository.
* `clean` is used with care when merging repos — it removes tracked files before checkout.

## Example

```yaml
steps:
  - name: "Deploy application snapshot"
    description: "Description of this step"
    envs:                        # this plugin runs on the host (no container)
      MY_VAR: "value"            # example environment variable
    plugin:
      name: "git_deploy"
      repo: "git@your-server.com:app_deploy.git"
      git_dir: "/opt/microCI/repos/app_deploy"
      work_tree: "/var/www/app"
      clean: true
```

## Notes

* Useful for static sites and release deployments.
* Separates repository history from the deployed files.

--8<-- "docs/snippets/common-fields.md"
