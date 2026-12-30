# microCI sent image

This image renders [sent](https://git.suckless.org/sent) presentations in **microCI**, packaging the sent renderer (compiled from source with the PDF patch applied) so presentation generation can run in a reproducible container.

## How to use with microCI

Use this image in a step that runs the `sent` plugin.

Example:

```yaml
steps:
  - name: "Render sent presentation"
    docker: "intmain/microci_sent:0.1.0"
    plugin:
      name: sent
      source: sent/microci.sent
      output: sent/microci.pdf
```

The image also provides a `sent-pdf` helper (`sent-pdf <output.pdf> <input.sent>`)
that renders a presentation headlessly under Xvfb; the `sent` plugin uses it
automatically when the step defines an `output`.

## Related documentation

- **microCI** docs: https://microci.dev
- Plugin documentation: `docs/plugins/263_plugin_sent.md`

## Default plugin

This image is used by the `sent` plugin.