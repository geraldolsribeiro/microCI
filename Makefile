### ----------------------------------------------------------------------
### Copyright (C) 2022-2026 Geraldo Ribeiro <geraldolsribeiro@gmail.com>
### ----------------------------------------------------------------------

SHELL=bash

VERSION=$(shell sed -n "s/#define microCI_version \"\([0-9\.]\+\)\"/\1/p" include/MicroCI.hpp)
FIRST_GIT_COMMIT=$(shell git rev-list --max-parents=0 HEAD)

.PHONY: all
all: build

.PHONY: build
build:
	microCI -u | bash
	microCI | bash

.PHONY: test
test:
	$(MAKE) -C test

# Nix workflow:
#   make nix-build  - build the flake and run the packaged binary
#   make nix-check  - evaluate the flake
#   make nix-test   - build from source and run the test suite in nix develop
#   make nix-dev    - open the Nix development shell
.PHONY: nix-build nix-check nix-test nix-dev
nix-build:
	nix build .
	./result/bin/microCI --version

nix-check:
	nix flake check

nix-test:
	nix develop -c bash -c 'make -C src clean all USE_BIN_COMPRESSION=0 USE_STATIC_LINKING=0 && bin/microCI --version && make -C test'

nix-dev:
	nix develop

microci.equivs:
	equivs-control $@

.PHONY: deb
deb: microci.equivs
	./git2dch.sh > debian/changelog
	sed -i "s/^Version:.*/Version: $(VERSION)/" $<
	DEB_BUILD_OPTIONS=nostrip equivs-build --full $<

.PHONY: rpm
rpm: deb
	alien -r microci_$(VERSION)_amd64.deb

.PHONY: clean
clean:
	$(RM) microci_*_amd64.buildinfo
	$(RM) microci_*_amd64.changes
	$(RM) microci_*_amd64.deb
	$(RM) microci_*.dsc
	$(RM) microci_*.tar.xz
	$(RM) microci-*.x86_64.rpm
	$(RM) microci_*_amd64.buildinfo
	$(RM) microci_*_amd64.changes
	$(RM) microci_*_amd64.deb
	$(RM) microci_*.dsc
	$(RM) microci_*.tar.xz

.PHONY: publish
publish:
	bin/microCI --number 7,9,11 | bash
