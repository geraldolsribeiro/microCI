# Propagate the editable illustrations in this folder into docs/images/.
#
#   make        copy every SVG listed in SVG_FILES into ../docs/images/,
#               optimized with svgo (falls back to a plain copy if svgo
#               is not installed)
#   make clean  remove the copied files from ../docs/images/
#
# Edit the SVG here (comments, ids and formatting stay intact in the
# source), run `make`, then commit both folders together.
#
# The docs/images/ copy is minified: structure, ids, <title>/<desc> and
# accessibility attributes are preserved, comments and whitespace are not.

DOCS_IMAGES := ../docs/images

SVG_FILES := \
	your_pipeline_your_perimeter_your_control.svg

.PHONY: all clean

all: $(SVG_FILES:%=$(DOCS_IMAGES)/%)

SVGO := svgo

$(DOCS_IMAGES)/%.svg: %.svg
	@command -v $(SVGO) >/dev/null 2>&1 \
		&& $(SVGO) $< -o $@ --quiet \
		|| cp -f $< $@
	@echo "propagated: $< -> $@"

clean:
	rm -f $(SVG_FILES:%=$(DOCS_IMAGES)/%)
