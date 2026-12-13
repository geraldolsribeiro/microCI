MANIM ?= .venv/bin/manimgl
SCENES := Intro Problem HowItWorks Closing
VIDEOS := $(SCENES:%=videos/%.mp4)

.PHONY: all test preview preview-intro preview-problem preview-how preview-closing render render-all clean

all: render

# Syntax/import check without opening a rendering window.
test:
	$(MANIM) --help >/dev/null
	$(MANIM) microCI.py --help >/dev/null
	python -m py_compile microCI.py

# Render all scenes at preview quality in a window, no pauses.
preview:
	@for scene in $(SCENES); do \
		$(MANIM) microCI.py $$scene -l -r 960x540; \
	done

preview-intro:
	$(MANIM) microCI.py Intro -l -r 960x540

preview-problem:
	$(MANIM) microCI.py Problem -l -r 960x540

preview-how:
	$(MANIM) microCI.py HowItWorks -l -r 960x540

preview-closing:
	$(MANIM) microCI.py Closing -l -r 960x540

# Incremental render: each scene is rendered only when its MP4 is missing or
# older than microCI.py. Scenes that are already up to date are skipped, so
# `make render` never redoes work that has not changed.
videos/%.mp4: microCI.py
	$(MANIM) microCI.py $* --headless -w

render: $(VIDEOS)

# Force a full re-render of every scene, ignoring existing MP4s.
render-all:
	rm -f $(VIDEOS)
	$(MAKE) render

clean:
	rm -rf media