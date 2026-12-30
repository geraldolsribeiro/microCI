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

# Builds the sent plain-text presentation tool from source
# (https://git.suckless.org/sent) and bundles it for microCI.
#
# sent is compiled at the pinned commit below with three patches applied, in
# order:
#   pdf-e3b86c2.diff        PDF export through cairo (bound to the `g` key)
#   toggle-mouse-cursor.diff  show/hide the X cursor (bound to the `x` key)
#   sent-pdf-cli.diff       headless export: `sent -o out.pdf in.sent`
#
# The default font is "JetBrainsMono Nerd Font Mono" and the farbfeld
# converters (2ff, png2ff, ff2png, ...) are installed so image slides work.

FROM debian:stable-slim AS builder
LABEL org.opencontainers.image.authors="Geraldo Luis da Silva Ribeiro <geraldolsribeiro@gmail.com>"

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        ca-certificates \
        git \
        libcairo2-dev \
        libfontconfig1-dev \
        libfreetype-dev \
        libjpeg-dev \
        libpng-dev \
        libx11-dev \
        libxft-dev \
        patch \
        pkg-config \
        wget \
    && rm -rf /var/lib/apt/lists/*

# farbfeld converters used by sent for image slides
WORKDIR /build/farbfeld
RUN wget -qO- http://dl.suckless.org/farbfeld/farbfeld-4.tar.gz | tar xz --strip-components=1 \
    && make \
    && make install

# sent at the pinned commit, then patched and built
WORKDIR /build/sent
RUN git clone https://git.suckless.org/sent . \
    && git checkout 882d54c225b83c762acf5bb3967f4890c3ecef86
COPY pdf-e3b86c2.diff toggle-mouse-cursor.diff sent-pdf-cli.diff ./
RUN git apply pdf-e3b86c2.diff \
    && patch -p1 --fuzz=3 < toggle-mouse-cursor.diff \
    && git apply sent-pdf-cli.diff \
    && sed -i 's/^\t"dejavu sans",$/\t"JetBrainsMono Nerd Font Mono",/' config.def.h \
    && sed -i '/^\t"roboto",$/d' config.def.h \
    && sed -i '/^\t"ubuntu",$/d' config.def.h \
    && make \
    && make install

FROM debian:stable-slim
LABEL org.opencontainers.image.authors="Geraldo Luis da Silva Ribeiro <geraldolsribeiro@gmail.com>"

# Runtime libraries for sent + farbfeld, plus Xvfb for headless PDF export
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        ca-certificates \
        fontconfig \
        libcairo2 \
        libfontconfig1 \
        libfreetype6 \
        libjpeg62-turbo \
        libpng16-16 \
        libx11-6 \
        libxft2 \
        unzip \
        wget \
        xauth \
        xvfb \
    && rm -rf /var/lib/apt/lists/*

# Default font: JetBrainsMono Nerd Font Mono (only the Mono family is installed)
RUN mkdir -p /usr/local/share/fonts/jetbrainsmono \
    && wget -qO /tmp/JetBrainsMono.zip \
        https://github.com/ryanoasis/nerd-fonts/releases/download/v3.5.1/JetBrainsMono.zip \
    && unzip -j -q /tmp/JetBrainsMono.zip "JetBrainsMonoNerdFontMono-*" \
        -d /usr/local/share/fonts/jetbrainsmono \
    && rm -f /tmp/JetBrainsMono.zip \
    && fc-cache -f

COPY --from=builder /usr/local/bin/sent /usr/local/bin/sent
COPY --from=builder \
    /usr/local/bin/2ff \
    /usr/local/bin/png2ff \
    /usr/local/bin/ff2png \
    /usr/local/bin/jpg2ff \
    /usr/local/bin/ff2jpg \
    /usr/local/bin/ff2pam \
    /usr/local/bin/ff2ppm \
    /usr/local/bin/

# Headless PDF export helper: runs `sent -o` under Xvfb. It is a shell wrapper
# (rather than invoking xvfb-run directly) because xvfb-run must not run as
# PID 1 -- see the script for the full rationale.
COPY --chmod=755 sent-pdf /usr/local/bin/sent-pdf

# Xvfb creates its socket in /tmp/.X11-unix. An unprivileged user (microCI
# runs containers with --user) cannot create that directory, so Xvfb falls
# back to abstract sockets and xvfb-run waits forever for a filesystem socket
# that never appears. Pre-create it world-writable so headless PDF export
# works for non-root users too.
RUN mkdir -p /tmp/.X11-unix && chmod 1777 /tmp/.X11-unix

WORKDIR /microci_workspace/
CMD ["bash"]