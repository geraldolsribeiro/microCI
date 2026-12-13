# What microCI does?

microCI reads a YAML pipeline definition—`.microCI.yml`—and generates a plain
Bash script. The generated script can be executed directly. No hidden
platform. No vendor lock-in.

<div align="center" markdown="1">

**YAML to Bash**

![YAML to Bash](images/microci-yaml_to_bash.svg)

</div>

## Plugins

Pipelines are composed of plugins—building, testing, linting, documenting,
packaging and deploying. Each plugin is one step in the YAML definition.

See the full [plugin reference](plugins/index.md).

## Use cases

* CI and CD
* release automation
* documentation generation
* static site publishing
* container building
* firmware delivery
* embedded software delivery
* Raspberry Pi Pico firmware builds
* internal operations

## The simple idea

**microCI** is built around a simple idea:

* write it once
* review it easily
* reproduce it anywhere