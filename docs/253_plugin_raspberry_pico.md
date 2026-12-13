# 📟 Raspberry Pico plugin

## Overview

The **microCI** `raspberry_pico` plugin provides a Raspberry Pi Pico build environment for RP2040 and RP2350 devices.
Use it when your pipeline needs the Pico SDK, CMake, the ARM cross-toolchain, and `picotool` to build firmware images for `pico`, `pico_w`, `pico2`, or `pico2_w`.

## Features

* **Pico SDK environment** — ships the Raspberry Pi Pico SDK. Use case: compile firmware without installing the SDK on the host.
* **Cross-compilation toolchain** — ARM toolchain required for Pico targets. Use case: build `.elf` and `.uf2` firmware artifacts.
* **CMake-based builds** — standard Pico SDK CMake workflows. Use case: `cmake -S . -B build`.
* **picotool support** — provides `picotool` for post-build inspection and firmware handling. Use case: inspect generated binaries or prepare images for deployment.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `raspberry_pico` plugin under `plugin`.

### Specific configuration

| Field   | Description                                                                                                               |
| ------- | ------------------------------------------------------------------------------------------------------------------------- |
| `name`  | string, required. Must be `raspberry_pico`.                                                                               |
| `board` | string, optional. Target board selector (`pico`, `pico_w`, `pico2`, `pico2_w`).                                           |
| `bash`  | string, conditional. Shell script run by the step (`/bin/bash`). Alternative `sh`. One of `bash` or `sh` must be present. |
| `sh`    | string, conditional. Shell script run by the step (`/bin/sh`).                                                            |

### Environment variables (in-container)

| Variable         | Value            | Purpose                                   |
| ---------------- | ---------------- | ----------------------------------------- |
| `PICO_SDK_PATH`  | `/opt/pico-sdk`  | Location of the Pico SDK.                 |
| `picotool_DIR`   | `/opt/picotool`  | Location of `picotool`.                   |
| `PICO_BOARD`     | board name       | Set by the parser when `board` is valid.  |

### Configuration notes

* The board name is validated against `pico`, `pico_w`, `pico2`, `pico2_w`; an invalid board triggers a debug warning (not an error).
* The default image is `intmain/microci_raspberry_pico`; network defaults to `none`, `run_as` to `user`.
* The `info` step requires `run_as: root`, `privileged: true` and a `volumes` mount of `/dev/bus/usb` — see the template `new/raspberry_pico.yml`.

## Example

```yaml
steps:
  - name: "Build Raspberry Pi Pico firmware"
    description: "Description of this step"
    docker: "intmain/microci_raspberry_pico:latest"  # default image for this plugin
    network: none                                    # default network for this plugin
    envs:
      PICO_BOARD: "pico2"                            # default; follows plugin.board
    plugin:
      name: raspberry_pico
      board: pico2                                   # pico | pico_w | pico2 | pico2_w
      bash: |
        rm -rf build
        cmake -S . -B build
        cmake --build build
```

Board information (requires USB access):

```yaml
steps:
  - name: "Pico board Information"
    docker: "intmain/microci_raspberry_pico:latest"
    only: info
    run_as: root
    privileged: true
    volumes:
      - source: /dev/bus/usb
        destination: /dev/bus/usb
        mode: rw
    plugin:
      name: raspberry_pico
      bash: |
        /opt/picotool/picotool info > info.txt
```

## Notes

* The image is intended for Raspberry Pi Pico family firmware projects based on RP2040 and RP2350 (`pico`, `pico_w`, `pico2`, `pico2_w`).
* The same documentation is mirrored in `dockerfiles/raspberry_pico/README.md` for image-specific usage.

--8<-- "docs/snippets/common-fields.md"
