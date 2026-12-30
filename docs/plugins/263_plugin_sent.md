# 📚 sent plugin

## Overview

The **microCI** `sent` plugin renders presentations from
[sent](https://git.suckless.org/sent) source files (`.sent`), the minimal
plain-text presentation tool. Use it when slides should be generated as part of
the same reproducible pipeline as the rest of the project.

## Features

* **PDF export** — with `output`, the presentation is rendered headlessly
  (under Xvfb) to a PDF file; no display required.
* **Interactive mode** — without `output`, sent runs fullscreen in the
  foreground, forwarding the host X11 session (`DISPLAY`, `/tmp/.X11-unix`
  and `XAUTHORITY`). It also works on Wayland sessions through XWayland.
* **Reproducible font** — the default font is JetBrainsMono Nerd Font Mono,
  baked into the Docker image.
* **Image slides** — the image ships the farbfeld toolset (`2ff`, `png2ff`,
  `ff2png`, `ff2jpg`, `jpg2ff`), so `@` image slides work out of the box.

## Setup and configuration

Add a pipeline step in `.microCI.yml` and configure the `sent` plugin under `plugin`.

### Specific configuration

|           |                                                                                             |
| --------- | ------------------------------------------------------------------------------------------- |
| `name`    | string; required. Must be `sent`.                                                           |
| `source`  | string; required. Input `.sent` file, relative to the repository root. Alias: `input`.      |
| `output`  | string; optional. Output PDF path. When omitted, sent runs interactively (X11 forwarding).  |

### Configuration notes

* `source` takes a single file; a list is rejected with an error.
* Interactive mode requires the `DISPLAY` environment variable; without it the
  step fails fast with a clear message.
* If X11 cookie authentication fails inside the container, allow local
  connections once on the host (`xhost +local:`) or use XWayland.
* Default image is `intmain/microci_sent:latest`.

## Example

```yaml
steps:
  - name: "Render sent presentation"
    description: "Render a .sent presentation to PDF"
    docker: "intmain/microci_sent:latest"  # default image for this plugin
    network: none                          # default network for this plugin
    plugin:
      name: "sent"
      source: "sent/microci.sent"          # input .sent file
      output: "sent/microci.pdf"           # remove this line for interactive mode
```

## Notes

* In interactive mode: arrow keys/space/`n`/`l` advance, `k`/`p` go back,
  `r` reloads, `g` saves a PDF, `x` toggles the cursor, `q`/`Esc` quits.
* The headless PDF is rendered at 1920x1080 (one PDF page per slide).

--8<-- "docs/snippets/common-fields.md"