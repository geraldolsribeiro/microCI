# MIT License
#
# Copyright (c) 2022-2026 Geraldo Luis da Silva Ribeiro
#
# ░░░░░░░░░░░░░░░░░
# ░░░░░░░█▀▀░▀█▀░░░
# ░░░█░█░█░░░░█░░░░
# ░░░█▀▀░▀▀▀░▀▀▀░░░
# ░░░▀░░░░░░░░░░░░░
# ░░░░░░░░░░░░░░░░░
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.

VERSION=0.2.1
IMAGE_NAME=microci_raspberry_pico
# arm64 requires a registered qemu/binfmt handler on the build host
# (docker run --privileged --rm tonistiigi/binfmt --install arm64);
# override with PLATFORMS=linux/amd64,linux/arm64 when available
PLATFORMS?=linux/amd64

.PHONY: all
all: publish

.PHONY: update
update:
	@for image in $$(awk '/^FROM/ { print $$2 }' Dockerfile); do \
		echo "Pulling $$image ..."; \
		docker pull $$image; \
	done

.PHONY: build
build:
	docker buildx build --platform linux/amd64 --load -t intmain/$(IMAGE_NAME):$(VERSION) -f Dockerfile --network=host .
	docker tag intmain/$(IMAGE_NAME):$(VERSION) intmain/$(IMAGE_NAME):latest

.PHONY: bash
bash:
	docker run --rm -it intmain/$(IMAGE_NAME):$(VERSION) bash

.PHONY: test
test:
	docker run --rm intmain/$(IMAGE_NAME):$(VERSION)
	docker run --rm intmain/$(IMAGE_NAME):$(VERSION) clang-format --version
	docker run --rm intmain/$(IMAGE_NAME):$(VERSION) clang-tidy --version
	docker run --rm intmain/$(IMAGE_NAME):$(VERSION) clang --version
		docker run --rm intmain/$(IMAGE_NAME):$(VERSION) clang-tidy-html || echo OK

.PHONY: publish
publish::
	docker login
	docker buildx build --platform $(PLATFORMS) --push -t intmain/$(IMAGE_NAME):$(VERSION) -f Dockerfile --network=host .

include ../UpdateReadme.mk
