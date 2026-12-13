# image_generation/

Editable source illustrations for microCI (hand-authored SVG — no raster
exports, no embedded fonts, no external assets).

| File | Purpose |
|------|---------|
| `your_pipeline_your_perimeter_your_control.svg` | "Your Pipeline. Your Perimeter. Your Control." — the CI/CD pipeline (source → build → test → package → deploy) contained entirely inside an organization's security perimeter; external services shown as optional/never required. Pairs with `docs/100_sovereignty.md`. |

## How to edit

Open the `.svg` in any text editor or vector tool (Inkscape, Illustrator):

- **Colors** — all live in the `<style>` class rules at the top of the file.
- **Text** — every label is a real `<text>` element; groups have `id`s
  (`#title-block`, `#perimeter`, `#pipeline`, `#external-world`,
  `#ownership-chips`).
- **Stages** — each pipeline stage is a self-contained `<g class="stage">`;
  copy one and adjust its `transform="translate(x, y)"` plus the arrows in
  `#pipeline-arrows` to add or remove a stage.
- **Canvas** — absolute layout in a `viewBox` of `1600×900`; the SVG scales
  to any size.

Quick raster preview (not committed):

```sh
rsvg-convert -w 1600 your_pipeline_your_perimeter_your_control.svg -o preview.png
```

## Propagating to the documentation site

Docs consume copies under `docs/images/`. After editing an SVG here, run:

```sh
make        # copy SVG_FILES into ../docs/images/, optimized with svgo
make clean  # remove the copies from ../docs/images/
```

Propagation runs `svgo` on the copy: the published version is minified
(comments/whitespace stripped, ~36% smaller) while structure, ids,
`<title>`/`<desc>` and accessibility attributes are preserved. If `svgo` is
not installed, `make` falls back to a plain copy.

Commit both folders together so the docs and the editable sources stay in sync.
