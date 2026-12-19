# Convert plugins/???_plugin_name.md -> ../help/name.txt
#
# NOTE: after regenerating the help/*.txt files you must run
# `make -C ../src` to refresh the matching ../include/help/*.hpp
# (the help text is embedded into the binary as C arrays).
# Typically: make -C docs clean && make -C docs && make -C src
PLUGINS_TXT=$(foreach f,$(wildcard plugins/???_plugin_*.md),../help/$(word 2,$(subst _plugin_, ,$(basename $(notdir $(f))))).txt)

.PHONY: all
all: \
	$(PLUGINS_TXT) \
	120_help.md \
	microCI_activity_diagram.puml

# Custom dracula style (docs/glow-dracula.json) with every "default text"
# color (#f8f8f2) removed: glow would otherwise wrap every padding word in
# a 20-byte default color sequence, bloating the embedded help ~30x.
# Text renders in the terminal's own foreground color; headings/links/bold
# colors are kept. Real glow resets are preserved, so no style leaks.
GLOW_STYLE=$(CURDIR)/glow-dracula.json

# Expand MkDocs snippet markers `--8<-- "docs/snippets/x.md"` with the
# referenced file content (paths are repo-root relative, so the leading
# docs/ is stripped) before rendering with glow.
../help/%.txt: plugins/???_plugin_%.md
	@echo "Creating $@..."
	@awk 'match($$0, /^--8<-- "([^"]+)"$$/, m) { path = m[1]; sub(/^docs\//, "", path); found = 0; while ((getline line < path) > 0) { print line; found = 1 }; close(path); if (!found) printf("snippet not found: %s\n", path) > "/dev/stderr"; next } { print }' $< | \
	  CLICOLOR_FORCE=1 glow --width 100 --style $(GLOW_STYLE) | \
	  sed 's/[[:space:]]*$$//' > $@

../bin/microCI:
	$(MAKE) -C ../src/

120_help.md: ../bin/microCI
	echo "# microCI Help" > $@
	echo "" >> $@
	echo "The basic usage can be obtained by passing the \`--help\` option:" >> $@
	echo "" >> $@
	echo "\`\`\`" >> $@
	echo "microCI --help" >> $@
	../bin/microCI --help | grep -v '^ *build: ' >> $@  # hide dev-build banner line
	echo "\`\`\`" >> $@

microCI_activity_diagram.puml: ../bin/microCI
	../bin/microCI --input ../.microCI.yml --activity-diagram > $@

# Touch the sources so the next `make` regenerates all help/*.txt files
# (and everything derived from them).
.PHONY: clean
clean:
	touch *.md plugins/*.md
