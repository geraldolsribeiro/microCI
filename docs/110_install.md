# Install microCI

microCI is designed to stay lightweight: one YAML pipeline, one generated Bash script, and a small set of runtime requirements.

## Requirements

microCI relies on a small set of standard tools:

* `bash` — runs the generated pipeline script
* `docker` — provides isolated execution environments for steps
* `jq` — handles JSON data when pipelines need to inspect or transform structured output
* `yq` — handles YAML data when pipelines need to read or update configuration files

These tools are necessary because microCI generates Bash and expects a minimal runtime layer to execute portable steps consistently across machines.

Pipelines that fetch or publish code over SSH also need an SSH key pair
(`ssh-keygen`) and a populated `~/.ssh/known_hosts` file. The microCI preflight
checks both and tells you how to fix them; to add a host key manually:

```bash
ssh-keyscan github.com >> ~/.ssh/known_hosts
chmod 644 ~/.ssh/known_hosts
```

Replace `github.com` with the hostname of your own git server.

At runtime, the simplicity stays the same: `microCI | bash`.

To run only specific steps, use `-O/--only` for a single named step or `-N/--number` with one or more comma-separated step numbers, such as `microCI --number 2,3,5`.

To temporarily skip specific plugins for a single run, use `-s/--skip-plugin` with a comma-separated list of plugin names, such as `microCI --skip-plugin cppcheck,doxygen`; the listed plugins' steps become no-ops.

## Install microCI

<div align="center" markdown="1">

![Install](images/microci-install.svg)</center>

</div>

```bash
curl -fsSL https://microci.dev/install.sh | bash
```

## Install with Nix

microCI is also available as a Nix flake for `x86_64-linux` and
`aarch64-linux`. Install the Nix package manager, then enable flakes if your
installation does not already enable them:

```bash
nix --extra-experimental-features 'nix-command flakes' \
  profile install github:geraldolsribeiro/microCI/v0.60.0
```

Run a specific release without installing it permanently:

```bash
nix run github:geraldolsribeiro/microCI/v0.60.0 -- --version
```

For a checkout, build and test the package with:

```bash
make nix-build
make nix-check
make nix-test
```

### Publishing a Nix release

For maintainers, publishing a Nix release requires:

1. Bump `microCI_version` in `include/MicroCI.hpp` and add the release notes to
   `Changelog.md`.
2. Update the locked Nixpkgs input with `nix flake lock`.
3. Verify the package with `nix build --no-update-lock-file .` and run
   `make nix-check` and `make nix-test`.
4. Merge the change, create and push a `vX.Y.Z` Git tag, and publish the GitHub
   release. Users can then install that immutable tag with the commands above.

## Install Docker Engine

Docker is a core requirement for microCI. It provides isolated execution environments for all pipeline steps, ensuring consistency and reproducibility across different machines and operating systems.

### Quick Installation

The fastest way to install Docker Engine on most Linux distributions:

```bash
curl -fsSL https://get.docker.com | sh
```

This script automatically detects your Linux distribution and installs Docker Engine with all necessary dependencies.

### Platform-Specific Installation

For detailed installation instructions tailored to your operating system, visit the official Docker documentation:

* **Linux**: [Install Docker Engine on Linux](https://docs.docker.com/engine/install/)
* **macOS**: [Install Docker Desktop on Mac](https://docs.docker.com/desktop/setup/install/mac-install/)
* **Windows**: [Install Docker Desktop on Windows](https://docs.docker.com/desktop/setup/install/windows-install/)

Per-distribution Docker Engine instructions:

* [Ubuntu](https://docs.docker.com/engine/install/ubuntu/)
* [Debian](https://docs.docker.com/engine/install/debian/)
* [Fedora](https://docs.docker.com/engine/install/fedora/)
* [RHEL](https://docs.docker.com/engine/install/rhel/)
* [CentOS](https://docs.docker.com/engine/install/centos/)
* [Rocky Linux](https://docs.docker.com/engine/install/rockylinux/)
* [AlmaLinux](https://docs.docker.com/engine/install/almalinux/)
* [Oracle Linux](https://docs.docker.com/engine/install/oraclelinux/)
* [Raspberry Pi OS](https://docs.docker.com/engine/install/raspberry-pi-os/)
* [Binaries](https://docs.docker.com/engine/install/binaries/)

### Post-Installation Configuration (Linux)

On Linux systems, Docker commands require elevated privileges by default. To use Docker as a non-root user:

```bash
sudo usermod -aG docker $USER
newgrp docker
```

After running these commands, log out and log back in for the group changes to take effect.

### Verify Installation

Confirm that Docker is properly installed and accessible:

```bash
docker --version
docker run hello-world
```

## Update

Keep the same workflow and refresh the binary:

<div align="center" markdown="1">

![Update](images/microci-update.svg)

</div>

```bash
microCI --update | bash
```

To track development builds instead:

```bash
microCI --update-dev | bash
```

## Remove

Remove microCI from your system:

<div align="center" markdown="1">

![Uninstall](images/microci-uninstall.svg)

</div>

```bash
microCI --uninstall | bash
```
