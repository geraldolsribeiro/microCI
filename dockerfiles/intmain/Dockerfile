# syntax=docker/dockerfile:1.6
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

# The official Node image is multi-architecture. Keeping Node in a separate
# stage gives amd64 and arm64 the matching upstream binaries and bundled npm.
FROM node:latest AS node

FROM debian:stable-slim

LABEL org.opencontainers.image.authors="Geraldo Luis da Silva Ribeiro <geraldolsribeiro@gmail.com>"

# The Node executable is dynamically linked against libatomic.so.1.
RUN apt-get update \
  && apt-get install -y --no-install-recommends \
    ca-certificates libatomic1 \
  && rm -rf /var/lib/apt/lists/*

COPY --from=node /usr/local/bin/node /usr/local/bin/node
COPY --from=node /usr/local/bin/npm /usr/local/bin/npm
COPY --from=node /usr/local/bin/npx /usr/local/bin/npx
COPY --from=node /usr/local/lib/node_modules /usr/local/lib/node_modules

# COPY follows the npm/npx symlinks, so recreate them after copying the files.
RUN rm -f /usr/local/bin/npm /usr/local/bin/npx \
  && ln -s /usr/local/lib/node_modules/npm/bin/npm-cli.js /usr/local/bin/npm \
  && ln -s /usr/local/lib/node_modules/npm/bin/npx-cli.js /usr/local/bin/npx

RUN \
  apt-get update \
  && apt-get install -y --no-install-recommends \
  ack \
  apt-utils \
  bash \
  bat \
  boxes \
  build-essential \
  ccache \
  cccc \
  checkstyle \
  clang \
  clang-format \
  cloc \
  cmake \
  cppcheck \
  cucumber \
  curl \
  detox \
  doctest-dev \
  dos2unix \
  doxygen \
  equivs \
  expect \
  fakeroot \
  flatbuffers-compiler \
  flawfinder \
  fonts-noto-color-emoji \
  g++ \
  gawk \
  gcovr \
  gifsicle \
  git \
  git-flow \
  git-gui \
  graphviz \
  imagemagick \
  inkscape \
  jpegoptim \
  jq \
  libarchive-dev \
  libcrypto++-dev \
  libev-dev \
  libflatbuffers-dev \
  libfontconfig1-dev \
  libhiredis-dev \
  libicu-dev \
  libidn11-dev \
  libidn2-0-dev \
  libjsoncpp-dev \
  libleveldb-dev \
  libmarkdown2-dev \
  libmemcached-dev \
  libncurses5-dev \
  libopencv-dev \
  libopenoffice-oodoc-perl \
  libpng++-dev \
  libpq-dev \
  libqrencode-dev \
  librocksdb-dev \
  librsvg2-bin \
  libssl-dev \
  libswitch-perl \
  libtclap-dev \
  libtiff5-dev \
  libtinyxml2-dev \
  libxcursor-dev \
  libxfixes-dev \
  libxft-dev \
  libxinerama-dev \
  libxrender-dev \
  libyaml-cpp-dev \
  libyaml-perl \
  libzipios++-dev \
  libzmq3-dev \
  lintian \
  make \
  openssh-client \
  optipng \
  plantuml \
  python-is-python3 \
  ranger \
  rocksdb-tools \
  ruby \
  ruby-dev \
  shellcheck \
  sloccount \
  sudo \
  uuid-dev \
  w3m \
  webp \
  xmlstarlet \
  xmlto \
  xsltproc \
  yamllint \
  yui-compressor \
  && rm -rf /var/lib/apt/lists/*

RUN npm install -g \
  @mryhryki/markdown-preview \
  codeceptjs \
  coffeescript \
  coffeescript-concat \
  compass-sass-mixins \
  css-combine \
  htmllint \
  htmllint-cli \
  http-server \
  js2coffee \
  js-beautify \
  jshint \
  sass \
  sass-migrator \
  snockets-cli \
  svgo \
  terser \
  typescript \
  esbuild \
  eslint \
  vue-cli \
  web-push \
  yarn

RUN gem install \
  cucumber \
  html-proofer \
  mdl \
  syntax --no-document

# libpsl-dev is required for build curl
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
  dctrl-tools \
  debian-goodies \
  libicu76 \
  libpsl-dev \
  wget \
  && rm -rf /var/lib/apt/lists/*

# From debian-goodies
# dpigs -n 200 -H > dpigs.txt


RUN useradd -m -s /bin/bash ci-user

ENV HOME=/home/ci-user
USER ci-user

CMD ["bash"]
