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

VERSION=0.2.2
IMAGE_NAME=microci_pandoc
PLATFORMS=linux/amd64


.PHONY: all
all: publish

.PHONY: update
update:
	@for image in $$(awk '/^FROM/ { print $$2 }' Dockerfile); do \
		echo "Pulling $$image ..."; \
		docker pull --platform linux/amd64 $$image; \
	done
	# There is no arm64 pandoc image, using amd64 for all

.PHONY: build
build: update
	DOCKER_BUILDKIT=0 docker buildx build --platform linux/amd64 --load -t intmain/$(IMAGE_NAME):$(VERSION) -f Dockerfile .
	docker tag intmain/$(IMAGE_NAME):$(VERSION) intmain/$(IMAGE_NAME):latest

.PHONY: test
test:
	docker run --rm intmain/$(IMAGE_NAME):latest --print-default-template=latex > default.latex
	docker run --rm intmain/$(IMAGE_NAME):latest --help

.PHONY: publish
publish:: update
	docker login
	DOCKER_BUILDKIT=0 docker buildx build --platform $(PLATFORMS) --push -t intmain/$(IMAGE_NAME):latest -t intmain/$(IMAGE_NAME):$(VERSION) -f Dockerfile .

.PHONY: bash
bash:
	docker run --rm -it --entrypoint /bin/sh intmain/$(IMAGE_NAME):$(VERSION)

.PHONY: fc-list
fc-list:
	docker run --rm -it --entrypoint fc-list intmain/$(IMAGE_NAME):$(VERSION)

include ../UpdateReadme.mk
