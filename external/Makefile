YAMLS=$(wildcard *.yml)
NAMES=$(basename $(YAMLS))
EXTERNALS=$(addprefix ../include/external/,$(addsuffix .hpp,$(NAMES)))

Q?=@

all: ../include/help/external.hpp $(EXTERNALS)

external_help.txt: $(YAMLS) Makefile
	$(Q)echo "Creating $@..."
	$(Q)echo "Fetch external options:" > $@
	$(Q)for i in $(NAMES); do \
		echo "  -e,--external $$i"; \
		echo -n "    "; \
		yq -r ".steps[].description" < $$i.yml; \
		echo -n "    "; \
		yq -r '.steps[].plugin.items[].git_archive // .steps[].plugin.items[].url // "not found"' < $$i.yml; \
		echo ; \
	done >> $@

../include/help/external.hpp: external_help.txt
	$(Q)echo "Creating $@..."
	$(Q)cat ../src/.header.cpp > $@
	$(Q)echo "// DON'T EDIT THIS FILE, INSTEAD UPDATE $^" >> $@
	$(Q)echo >> $@
	$(Q)for i in $(NAMES); do echo "#include \"external/$$i.hpp\""; done >> $@
	$(Q)echo >> $@
	$(Q)echo "// clang-format off" >> $@
	$(Q)xxd -i $^ | sed "s/ 0x0a/\n\n\n  0x0a/g" >> $@
	$(Q)echo "// clang-format on" >> $@

../include/external/%.hpp: ../external/%.yml
	$(Q)echo "Creating $@..."
	$(Q)cat ../src/.header.cpp > $@
	$(Q)echo "// DON'T EDIT THIS FILE, INSTEAD UPDATE $^" >> $@
	$(Q)echo "// clang-format off" >> $@
	$(Q)xxd -i $^ | sed "s/ 0x0a/\n\n\n  0x0a/g" >> $@
	$(Q)echo "// clang-format on" >> $@
