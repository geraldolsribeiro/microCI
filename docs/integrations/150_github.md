# 🤖 GitHub integration

Use GitHub Actions to run microCI on every push.

## Example workflow

```yaml
name: Execute microCI pipeline

on: [push]

jobs:
  execute-docker:
    runs-on: ubuntu-latest
    steps:
      - name: Check out repository
        uses: actions/checkout@v5

      - name: Run standard Docker container
        run: |
          curl -fsSL github.com/geraldolsribeiro/microci/releases/download/latest/microCI -o microCI
          chmod 755 ./microCI
          mkdir -p ~/.ssh/
          touch ~/.ssh/config
          ssh-keyscan github.com >> ~/.ssh/known_hosts
          ssh-keygen -t ed25519 -f ~/.ssh/id_ed25519 -N "" -q
          ./microCI | bash

      - name: Save Multiple Outputs
        uses: actions/upload-artifact@v5
        with:
          name: multi-artifact
          path: |
            prog_c
            prog_cpp
```

## How this project's own workflow is structured

The
[.github/workflows/c-cpp.yml](https://github.com/geraldolsribeiro/microCI/blob/master/.github/workflows/c-cpp.yml)
file in this repository is a complete, real-world example. It defines three jobs:

- **`linux`** — runs entirely inside a container (`container: image:
  debian:trixie-slim`) for reproducible builds: installs dependencies,
  builds with `make -C src clean all USE_BIN_COMPRESSION=1`, packages
  `.deb`/`.rpm`, and uploads three artifacts (`microCI-linux`,
  `package-deb`, `package-rpm`).
- **`windows`** — builds the Windows binary with
  [`msys2/setup-msys2@v2`](https://github.com/msys2/setup-msys2) (UCRT64)
  and `defaults.run.shell: msys2 {0}`, then uploads the zip artifact.
- **`release`** — runs on push only (`if: github.event_name == 'push'`),
  waits for `linux` (`needs: [linux]`), downloads all artifacts, generates
  `microCI.sha256`, and publishes everything under the `latest`
  pre-release tag with
  [`marvinpinto/action-automatic-releases`](https://github.com/marvinpinto/action-automatic-releases).

That release job is where the binary downloaded in the example workflow
above comes from:

```yaml
  release:
    if: github.event_name == 'push'
    needs: [linux]
    runs-on: ubuntu-latest
    permissions:
      contents: write
    steps:
      - uses: actions/download-artifact@v5
      - name: Generate SHA-256 checksum
        run: |
          cd microCI-linux
          sha256sum microCI > microCI.sha256
      - uses: "marvinpinto/action-automatic-releases@latest"
        with:
          repo_token: "${{ secrets.GITHUB_TOKEN }}"
          automatic_release_tag: "latest"
          prerelease: true
          title: "Development Build"
          files: |
            microCI-linux/microCI
            microCI-linux/microCI.sha256
            microCI-windows/microCI_*.zip
            package-deb/microci_*.deb
            package-rpm/microci-*.x86_64.rpm
```

## Patterns worth copying

* Pin the build environment with `container: image: ...` for reproducible
  builds.
* Pass files between jobs with `actions/upload-artifact` /
  `actions/download-artifact` instead of re-building.
* Releases need `permissions: contents: write`; `secrets.GITHUB_TOKEN` is
  provided automatically — no extra secret required.
* Gate release-only jobs with `if: github.event_name == 'push'` so pull
  requests never publish.
* Each job can be disabled temporarily by uncommenting `if: false` at the
  top of the job (as the workflows here do).

## Reference project

This workflow is used in [`geraldolsribeiro/microCI-template-cpp`](https://github.com/geraldolsribeiro/microCI-template-cpp) at `.github/workflows/microci.yml`.

## Notes

* Generate the pipeline with `microCI`, then execute it with `bash`.
* Make sure the runner has SSH access if your pipeline pulls private repositories.
* Upload any build artifacts you want to keep after the job finishes.
