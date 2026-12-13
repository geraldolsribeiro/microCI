# AGENTS.md

Guidance for AI coding agents working on the microCI demonstration videos in
this directory.

## Purpose

`microCI.py` contains a ~60-second presentation for the microCI project, built
with [ManimGL](https://github.com/ManimCommunity/manim) (the `manimgl`
package). The videos tell one story: what microCI is, why vendor CI locks you
in, how a pipeline becomes auditable Bash, and why that means a sovereign CI
you control.

## Stack

- ManimGL (`pip install 'git+https://github.com/MathItYT/manimgl.git'`),
  verified with ManimGL 1.7.2 and Python 3.13 (requires Python 3.10+)
- FFmpeg for video encoding
- System libraries: Cairo, Pango, PortAudio (development headers)

Debian/Ubuntu system dependencies:

```bash
sudo apt-get update
sudo apt-get install -y pkg-config libcairo2-dev libpango1.0-dev portaudio19-dev ffmpeg
```

## Environment

Use the local virtual environment `.venv/` (never commit it):

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install 'git+https://github.com/MathItYT/manimgl.git'
```

To reuse the environment later: `source .venv/bin/activate`.
To leave it: `deactivate`.

## Scenes

Each scene is a class in `microCI.py` deriving from `Scene`; its `construct`
method builds the objects and animations. Scene order defines the narrative:

| Scene        | Class         | Content                                            |
| ------------ | ------------- | -------------------------------------------------- |
| Intro        | `Intro`       | brand and promise                                   |
| Problem      | `Problem`     | vendor lock-in: where does the pipeline run?        |
| HowItWorks   | `HowItWorks`  | what if a pipeline were just text? YAML to Bash     |
| Closing      | `Closing`     | sovereign CI: security and the call to action       |

Staging principles (3Blue1Brown style), applied throughout:

- Lead with visual intuition; never dump a finished screen at once.
- Reveal step by step; keep the screen uncluttered with generous spacing.
- Transform and morph existing mobjects (`Transform`, `ReplacementTransform`,
  `.animate`) instead of clearing and redrawing.
- Open each scene with a question or tension that motivates the next step.
- Default to 2D; let `self.wait()` pauses carry the story.

Useful ManimGL building blocks: `Text(...)`, `Tex(...)`, geometric mobjects
(`Circle()`, `Square()`, `Line()`), `self.play(...)`, `self.wait(...)`,
`self.add(...)`.

## Commands

All commands run from this directory with the environment activated.
The `Makefile` is the single entry point; `make` (no target) is an alias
for `make render`.

| Command                     | Behaviour                                                        |
| --------------------------- | ---------------------------------------------------------------- |
| `make test`                 | Syntax/import check (`manimgl --help`, `microCI.py --help`, `py_compile`). Run this after every edit. |
| `make preview`              | All scenes at 960x540 in a window, no pauses.                    |
| `make preview-<scene>`      | One scene at 960x540 in a window; press `Esc` to close.          |
| `make render`               | Full presentation, headless, writes MP4 files to `videos/`. Incremental: scenes whose MP4 is missing or older than `microCI.py` are re-rendered, up-to-date scenes are skipped. |
| `make render-all`           | Forces a full re-render of every scene, ignoring existing MP4s.   |
| `make clean`                | Removes generated media.                                         |

Scene names for `preview-<scene>`: `intro`, `problem`, `how`, `closing`.

`custom_config.yml` sets the preview window size (960x540). For direct
ManimGL usage: `manimgl microCI.py Intro -w -l`.

## Rules

- Edit scenes only in `microCI.py`; keep one class per scene, in the order
  shown in the scene table above.
- Keep the full presentation around 60 seconds.
- Generated artifacts are gitignored and must never be committed:
  `.venv/`, `media/`, `videos/`, `__pycache__/`, `latex_cache/`, `*.mp4`.
- After editing, always run `make test` first, then the matching
  `make preview-<scene>` while iterating, and `make render` only once the
  scene looks right.
- Verify facts about microCI (CLI flags, plugin names, defaults) against the
  repository sources before putting them on screen.

## Troubleshooting

- `pangocairo` or `portaudio.h` missing during install: install the system
  dependencies above and re-run the pip command.
- `manimgl` not found: activate the environment, or call it directly:
  `.venv/bin/manimgl microCI.py Intro`.
