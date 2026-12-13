# Sovereignty

**Built for environments where trust is non-negotiable.**

<div align="center" markdown="1">

![Your Pipeline. Your Perimeter. Your Control](images/sovereignty.png)

</div>

Modern CI/CD platforms ask a simple question of every organization that adopts
them: *where does your code live while it is being built?* Cloud CI answers
with a vendor's datacenter. Your source code, your credentials, your build
artifacts and your deployment workflows pass through infrastructure you do not
control, audited by no one you trust, governed by a provider you cannot
negotiate with.

For commercial software that may be an acceptable trade. For defense programs,
aerospace qualification, tactical systems and classified work, it is not a
trade at all. It is an exposure.

**microCI was built for the opposite answer.**

microCI runs every stage of the pipeline—checkout, compilation, testing,
packaging and deployment—entirely inside your own security perimeter. Not as a
cloud feature you can opt into. As the only way the tool works.

## The problem with cloud CI

Every cloud-hosted pipeline shares the same exposure profile:

* **Source code leaves the perimeter.** Repositories are mirrored, cloned or
  streamed to third-party runners.
* **Credentials leave the perimeter.** Tokens, keys and signing secrets are
  stored in vendor systems and injected into vendor processes.
* **Artifacts leave the perimeter.** Build outputs are uploaded to vendor
  storage, often retained far longer than your policy allows.
* **The toolchain is someone else's.** You build with the compilers, plugins
  and images the provider selects and updates for you.
* **Availability is someone else's decision.** An outage, a pricing change or
  a policy shift can stop your program overnight.
* **Nothing is auditable end-to-end.** The pipeline logic lives inside a
  vendor's configuration language and execution black box.

Each of these is a supply-chain risk, an accreditation obstacle, and a
sovereignty problem.

## The microCI answer

| Problem                             | microCI solution                                  |
| ----------------------------------- | ------------------------------------------------- |
| Source code leaves the perimeter    | Code never moves; pipelines run where your code is. |
| Credentials leave the perimeter     | Secrets stay on your hosts; never stored by a vendor. |
| Artifacts leave the perimeter       | Artifacts land on your filesystem and your servers. |
| The toolchain is someone else's     | You define every image, toolchain and dependency.   |
| Availability is someone else's call | No vendor to go down: one static binary.           |
| Nothing is auditable end-to-end     | Your YAML generates plain Bash you can read and diff. |

There is no free tier, no premium plan, no vendor account, and no telemetry.
microCI does not phone home, and it never needs to. The only network activity
in an entire pipeline comes from steps you explicitly configure—and even those
can be pointed at your own infrastructure or at local files (see below).

## Air-gapped by design

<div align="center" markdown="1">

![Your Pipeline. Your Perimeter. Your Control.](images/your_pipeline_your_perimeter_your_control.svg)

</div>

Air-gapped operation is not a mode microCI supports. It is the environment
microCI assumes.

**One file, no dependencies.** microCI compiles to a single statically linked
binary. There is nothing to install from a package repository, nothing to
license, no runtime to download. Copy the binary to the classified network—on
a sanctioned medium, under your transfer procedure—and it runs. On the host
side, the generated script uses the standard toolkit—bash, Docker and jq—and
nothing else.

**Containers start offline.** Every pipeline step runs in its own Docker
container, and the default network mode is `none`: the step begins with no
network access at all. Steps that genuinely need connectivity (`fetch`,
package installation, `git push`) declare `network: bridge` or `network: host`
explicitly, in the pipeline definition you review.

**Images are yours to stage.** Pin the exact image tag or digest for every
step, load it onto the air-gapped hosts with `docker load` during your
transfer procedure, and the pipeline consumes what you staged. Pull frequency
is governed by `MICROCI_DOCKER_PULL_CACHE_HOURS` (default 12); raise it to
effectively disable pulls on a disconnected network.

**Dependencies arrive through your channels.** The `fetch` plugin—microCI's
only network-aware component—does not require the public internet:

* **Internal Git servers.** `git_archive` pulls from the Git servers on your
  network—internal GitLab, Gitea, or any server that permits `git archive`
  over SSH—using your own SSH keys (`ssh.copy_from`) or tokens. Nothing is
  fetched from github.com unless you ask for it.
* **Internal artifact servers.** `url` retrieves files from whatever HTTP(S)
  endpoint you operate: an internal Nexus, Artifactory, or file server.
* **Local sources.** `offline` points a fetch item at a local archive
  (`file://…` or a plain path). On a fully disconnected network, every
  dependency can come from media you control.

GitHub is one possible source among many. microCI has no hard dependency on
it, or on any other external service.

## Auditable end to end

Accreditation favors boring, inspectable technology. microCI is exactly that:

* **The pipeline is data.** A `.microCI.yml` file is plain, versioned YAML.
  Changes are diffs your configuration board can review.
* **The build script is visible.** microCI generates a plain Bash script from
  your YAML. Read it, diff it, sign it. There is no hidden execution engine
  between your definition and the commands that run.
* **Execution is isolated.** Each step runs in a dedicated container with
  controlled resource access, a chosen user (`run_as`), and a chosen network
  mode. Deterministic environments replace shared, long-lived build servers.
* **Results are reproducible.** The same pipeline, the same images, the same
  inputs produce the same outputs—on a laptop, a build server, or a
  laboratory rig.

## One pipeline. Every environment.

Environment drift is a security problem as much as an operational one.
microCI eliminates it by treating the pipeline itself as a portable asset.
The exact same definition runs:

* on a developer laptop
* on an engineering workstation
* on an on-premises build server
* in an isolated laboratory
* inside a secure datacenter
* in classified or air-gapped environments

What runs in the most restrictive environment is precisely what was validated
on the desk beside it.

## Built for mission-critical programs

* Defense and military systems
* Aerospace and aviation programs
* Tactical communication systems
* Embedded and firmware development
* Government and public sector projects
* Critical infrastructure
* Regulated private enterprise environments

These programs demand deterministic builds, traceability, auditability, and
strict control over software assets. microCI was built to those requirements,
not adapted to them.

## Supply chain control without vendor lock-in

Teams remain free to use standard Docker containers, build custom images for
proprietary toolchains, integrate classified build systems, operate fully
disconnected, and retain complete ownership of their pipeline definitions.

There is no requirement to adopt a proprietary cloud service, and no mechanism
by which a vendor can take your operational control away.

## The microCI philosophy

The sovereignty illustration represents more than a CI/CD system. It
represents a delivery model in which the organization owns its code, its
infrastructure, its processes, and its security posture.

Every build stays under your control.

Every artifact remains within your perimeter.

Every deployment follows your rules.

**microCI delivers modern CI/CD automation while preserving what matters
most: sovereignty, security, and trust.**