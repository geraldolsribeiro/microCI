# 🐳 Docker registry replacement

Every step runs inside a docker container, and microCI pulls each image the
pipeline uses before running the steps (see
[Default docker images per plugin](plugins/261_plugin_default_docker_images.md)).

If you build or run microCI where the public images are not reachable — an
air-gapped network, a corporate proxy, or a private registry that mirrors the
images you need — you can rewrite every image name to a mirror with the
top-level `registry.replace:` map.

## Usage

Add a top-level `registry:` block to your `.microCI.yml`:

```yaml
registry:
  replace:
    "debian:stable-slim": "registry.example.com/mirror/debian:stable-slim"
    "intmain/microci_cpp_compiler:latest": "registry.example.com/mirror/cpp_compiler:latest"
    "alpine:3.19": "registry.example.com/mirror/alpine:3.19"
```

Each key is an image name used by the pipeline, and each value is the image
name to use instead. microCI rewrites the name everywhere it appears: both in
the generated `docker run` commands and in the list of images pulled before the
steps run.

## Semantics

* **Exact, whole-name matching.** A key replaces only that exact image string.
  `debian:stable-slim` matches `debian:stable-slim` and nothing else — it does
  not match `debian:stable-slim-bullseye`, `library/debian:stable-slim`, or any
  other tag or repository. There is no prefix matching, wildcard, or regular
  expression.
* **Unmatched names are left untouched.** Images with no entry in
  `registry.replace:` are used as written, so you only list the images you
  actually want to redirect.
* **Applies to every image source.** The step-level `docker:` key, the plugin
  default image, and the global `docker:` default are all subject to the
  replacement, because every image is resolved through the same path.
* **Applied at generation time.** The generated bash script already contains
  the replaced names, so the rewritten script runs anywhere — including on a
  machine with no access to the original registry.

## Example

A pipeline that relies on the default images:

```yaml
docker: "debian:stable-slim"
steps:
  - name: build
    plugin: cpp
  - name: lint
    plugin: cppcheck
```

`cpp` and `cppcheck` both default to `intmain/microci_cpp_compiler:latest`, and
the global default is `debian:stable-slim`. Redirecting both to a mirror:

```yaml
docker: "debian:stable-slim"
registry:
  replace:
    "debian:stable-slim": "registry.example.com/mirror/debian:stable-slim"
    "intmain/microci_cpp_compiler:latest": "registry.example.com/mirror/cpp_compiler:latest"
steps:
  - name: build
    plugin: cpp
  - name: lint
    plugin: cppcheck
```

produces a script that pulls and runs
`registry.example.com/mirror/debian:stable-slim` and
`registry.example.com/mirror/cpp_compiler:latest`.

## Limitations

* The replacement image must exist and be pullable under the new name;
  microCI does not verify that the mirror has it.
* Images used by plugins with a fixed, hardcoded image that does not go through
  the standard resolution (currently `mkdocs_material`) are not rewritten;
  support for those is tracked separately.