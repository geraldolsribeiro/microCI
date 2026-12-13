#!/usr/bin/env bash
#
# microCI installer.
#
#     curl -fsSL https://microci.dev/install.sh | bash
#
# Linux (x86_64): downloads the `microCI` binary from the latest GitHub release
# (or the one pinned by MICROCI_VERSION), verifies it, skips the install when an
# identical binary is already in place, and installs it to ${PREFIX:-/usr}/bin.
# macOS: installs with Homebrew (brew install geraldolsribeiro/tap/microci).
#
# Settings (all optional):
#   MICROCI_VERSION  install a specific release instead of latest (e.g. 0.53.2)
#   MICROCI_SHA256   verify the download against this SHA-256 checksum
#                    (otherwise the release's microCI.sha256 file is used when
#                    published; releases without one install with a warning)
#   PREFIX           install prefix (default: /usr, i.e. /usr/bin)
set -euo pipefail

REPO="geraldolsribeiro/microCI"

say() { printf '%s\n' "$*"; }
die() { printf 'microCI installer: %s\n' "$*" >&2; exit 1; }

# full path of the binary put in place by linux_install()
INSTALLED_BIN=""

linux_install() {
  case "$1" in
    x86_64|amd64) ;;
    *) die "this computer ($1) is not supported yet; the release ships an x86-64 binary only." ;;
  esac

  command -v curl >/dev/null 2>&1 \
    || die "curl is required but was not found; install it (for example: sudo apt install curl) and run this again."

  # ---- download into a temporary folder (never straight to the final path)
  local work
  work=$(mktemp -d "${TMPDIR:-/tmp}/microci-install.XXXXXX") || die "cannot create a temporary folder"
  # shellcheck disable=SC2064  # expand $work now, on purpose (it is function-local)
  trap "rm -rf '$work'" EXIT INT TERM

  local url
  if [ -n "${MICROCI_VERSION:-}" ]; then
    url="https://github.com/$REPO/releases/download/v${MICROCI_VERSION#v}/microCI"
    say "Downloading microCI $MICROCI_VERSION from GitHub..."
  else
    url="https://github.com/$REPO/releases/latest/download/microCI"
    say "Downloading the latest microCI from GitHub..."
  fi
  curl -fsSL --connect-timeout 15 --max-time 300 --retry 2 "$url" -o "$work/microCI" \
    || die "the download failed; check that https://github.com is reachable and run the same command again. Nothing was installed."

  head -c 4 "$work/microCI" | od -An -tx1 | tr -d ' \n' | grep -q 7f454c46 \
    || die "the downloaded file is not a Linux executable; nothing was installed."

  # ---- verify the download when possible; the installation still works when
  # the release publishes no microCI.sha256 or no sha256sum tool is available
  local sha_cmd="" expected="" source="" got=""
  command -v sha256sum >/dev/null 2>&1 && sha_cmd="sha256sum"
  [ -n "$sha_cmd" ] && got=$($sha_cmd "$work/microCI" | cut -d' ' -f1)

  if [ -n "${MICROCI_SHA256:-}" ]; then
    expected="${MICROCI_SHA256#sha256:}"
    source="MICROCI_SHA256"
  elif [ -n "$sha_cmd" ] && curl -fsSL "${url%/*}/microCI.sha256" -o "$work/microCI.sha256" 2>/dev/null; then
    expected=$(awk '{ print $1; exit }' "$work/microCI.sha256")
    source="the release"
  fi

  if [ -n "$expected" ]; then
    # An explicitly requested verification must not be silently skipped.
    [ -n "$sha_cmd" ] || die "$source requested checksum verification, but sha256sum is not installed."
    [ "$got" = "$expected" ] \
      || die "checksum mismatch (verified against $source): got $got, wanted $expected. Nothing was installed."
    say "  Checksum ok ($source)."
  elif [ -z "$sha_cmd" ]; then
    say "Warning: sha256sum was not found; skipping checksum verification."
  else
    say "Warning: this release publishes no microCI.sha256; skipping checksum verification."
  fi

  # ---- skip the install when an identical binary is already in place
  local bin="${PREFIX:-/usr}/bin"
  if [ -n "$got" ] && [ -x "$bin/microCI" ] && [ "$(sha256sum "$bin/microCI" | cut -d' ' -f1)" = "$got" ]; then
    say "microCI is already installed at $bin/microCI (identical to the release download); skipping installation."
    "$bin/microCI" --version
    exit 0
  fi

  # ---- install into ${PREFIX:-/usr}/bin
  say "Installing to $bin/microCI..."
  if mkdir -p "$bin" 2>/dev/null && [ -w "$bin" ]; then
    install -m 755 "$work/microCI" "$bin/microCI" || die "cannot install to $bin."
  elif [ "$(id -u)" -ne 0 ] && command -v sudo >/dev/null 2>&1; then
    sudo mkdir -p "$bin" || die "cannot create $bin even with sudo."
    sudo install -m 755 "$work/microCI" "$bin/microCI" || die "cannot install to $bin even with sudo."
  else
    die "cannot write to $bin; run as root, or set PREFIX to a writable directory."
  fi

  INSTALLED_BIN="$bin/microCI"
}

main() {
  local binary
  case "$(uname -s)" in
    Darwin)
      command -v brew >/dev/null 2>&1 \
        || die "Homebrew was not found; install it from https://brew.sh and run this again."
      say "Installing microCI with Homebrew..."
      brew install geraldolsribeiro/tap/microci
      binary="microCI"
      ;;
    Linux)
      linux_install "$(uname -m)"
      binary="$INSTALLED_BIN"
      ;;
    *)
      die "unsupported operating system: $(uname -s); Linux x86_64 and macOS are supported."
      ;;
  esac

  say "✅ microCI installed successfully!"
  "$binary" --version
}

main "$@"