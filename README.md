# Write your pipeline once. Execute it anywhere.

<div align="center" markdown="1">

[![C/C++ CI](https://github.com/geraldolsribeiro/microCI/actions/workflows/c-cpp.yml/badge.svg)](https://github.com/geraldolsribeiro/microCI/actions/workflows/c-cpp.yml)
![GitHub Downloads (all assets, all releases)](https://img.shields.io/github/downloads/geraldolsribeiro/microCI/total)
![GitHub Release Date](https://img.shields.io/github/release-date/geraldolsribeiro/microCI)
![GitHub Commit Activity](https://img.shields.io/github/commit-activity/t/geraldolsribeiro/microCI)
![GitHub Created At](https://img.shields.io/github/created-at/geraldolsribeiro/microCI)

</div>

**Built for environments where trust is non-negotiable.** **microCI** runs every
stage of the pipeline—checkout, build, test, package, deploy—entirely inside
your own security perimeter, so source code, artifacts, credentials, and
deployment workflows never leave your infrastructure. For defense and military
systems, that means deterministic, reproducible builds and full supply-chain
control without external CI providers or vendor lock-in—trusted execution that
can run in classified or air-gapped environments.
[Enforce sovereignty](100_sovereignty.md).

## Execute anywhere

Run the pipeline defined in `.microCI.yml` with a single command—on your
laptop, a build server, or an air-gapped host:

```bash
microCI | bash
```

microCI reads the file, generates a plain Bash script, and pipes it straight
to the shell. No agent, no platform, no vendor.

<div align="center" markdown="1">

![How to execute](docs/images/microci-execute.svg)

</div>

The generated script can be executed directly. No hidden platform. No vendor lock-in.

<div align="center" markdown="1">

**YAML definition to Bash script**

![YAML to Bash](docs/images/microci-yaml_to_bash.svg)

</div>

## Install

microCI is a single static binary. At runtime it only needs `bash` and `docker`
(`jq` and `yq` only when your pipeline inspects JSON/YAML data):

```bash
curl -fsSL https://microci.dev/install.sh | bash
```

Full guide — platforms, Nix, Docker Engine, update and remove:
<https://microci.dev/110_install/>.

## Why microCI exists?

Traditional CI systems lock your workflow to a vendor:

* GitHub Actions -> GitHub
* GitLab CI -> GitLab
* Jenkins -> Jenkins

**microCI** breaks that lock-in.

Define automation in YAML. Generate plain Bash. Run the same pipeline anywhere.

* locally
* on CI servers
* on deployment servers
* in containers
* behind webhooks

<div align="center" markdown="1">

![Portable Pipelines](docs/images/microci-ci_cd_pipeline.svg)

</div>

**microCI** focuses on:

* pipeline portability
* auditability
* reproducibility
* vendor independence
* local-first execution

The result: one pipeline definition, one source of truth, one script, everywhere.

Curious how it works under the hood? See [What microCI does?](101_what_microci_does.md).
Prefer editing your pipeline visually? Start the [embedded editor](122_embedded_editor.md) with `microCI --editor`.
Running pipelines on a server or learning embedded software? See [related projects](https://microci.dev/170_related_projects/).

## Support the project

microCI is free, MIT-licensed, and maintained in spare time. If it saves you
vendor lock-in, consider [funding its development](998_funding.md) — or just
star the repository and send pull requests.
