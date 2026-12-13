# Image generation prompt

Prompt used (or to be used) to generate an illustration matching
`your_pipeline_your_perimeter_your_control.svg`. Edit this prompt and feed it
to an image generation model, or hand-edit the `.svg` directly.

---

Create a clean, professional flat-vector infographic illustration titled
**"Your Pipeline. Your Perimeter. Your Control."** in landscape format
(16:9, e.g. 1600×900), suitable for a technical audience and documentation.

## Layout

- Bold title centered at the top: "Your Pipeline. Your Perimeter. Your Control."
- Center of the canvas: a large, clearly defined **organizational security
  perimeter** — a rounded rectangle with a thick solid green border and a
  subtle lighter green fill, with a second thin dashed outline just inside it
  to emphasize the boundary. A rounded label tab sits on the top-left of the
  boundary with a shield-and-checkmark icon and the text
  **"YOUR SECURITY PERIMETER"**.
- Inside the perimeter, near the top: a small caption reading
  "Your servers · your network · your storage · air-gap capable".

## Pipeline inside the boundary

A horizontal row of five white rounded cards connected by blue arrows, each
with a simple line icon, a bold label and a small gray subtitle:

1. **Source** — code brackets icon — "your Git repository"
2. **Build** — gear icon — "compile & link"
3. **Test** — circled checkmark icon — "verify quality"
4. **Package** — box icon — "your artifacts"
5. **Deploy** — up-arrow-from-tray icon — "your targets"

Below the row, centered inside the perimeter:

- "All execution and artifacts remain inside this boundary."
- In bold blue: "No mandatory external services."

## External world outside the boundary

On the right margin, outside the perimeter: three light-gray dashed boxes
labeled "External CI SaaS", "Public artifact cloud" and "Vendor agents /
telemetry". Each box connects toward the perimeter with a faint dashed line
that is **crossed out with a red ✕**, making clear these services are refused
by default. Under the boxes, a small red note: "optional — never required".

## Bottom strip

Three light-blue rounded pills centered along the bottom:

- "You own the infrastructure"
- "Your code never leaves"
- "No mandatory external services"

## Style

- Flat vector design, crisp geometry, generous white space; no photorealism,
  no 3D, no drop shadows.
- Palette: white background; dark navy-gray text; green (#2e7d32) for the
  perimeter and pipeline; blue (#1565c0) for arrows and highlights; red
  (#c62828) only for the crossed-out external links; gray for the optional
  outside world.
- Modern sans-serif typography; all text rendered crisply, no garbled
  lettering.
- The overall message must read instantly: a complete CI/CD pipeline that
  lives, runs and stores everything entirely inside infrastructure the
  organization owns and controls, with no mandatory dependency on external
  services.
