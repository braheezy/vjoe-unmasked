#!/usr/bin/env bash
# Run before Python is necessarily available on the host.
set -euo pipefail
cd "$(dirname "$0")/.."

fail() { echo "$*" >&2; exit 1; }
case "${1:-}" in
  setup) ;;
  decomp)
    [[ -f Viewtiful-Joe.iso ]] || fail "Place your US GameCube ISO (GVJE08 revision 0) at $PWD/Viewtiful-Joe.iso and retry."
    ;;
  *) fail "Usage: task setup or task decomp" ;;
esac

install_linux() {
  local packages=(ca-certificates curl ninja-build python3 unzip zstd git rsync file)
  local missing=() elevate=() package manager
  if command -v apt-get >/dev/null; then
    manager=apt-get
    for package in "${packages[@]}"; do
      if [[ $(dpkg-query -W -f='${Status}' "$package" 2>/dev/null || true) != 'install ok installed' ]]; then
        missing+=("$package")
      fi
    done
  elif command -v dnf >/dev/null; then
    manager=dnf
    for package in "${packages[@]}"; do
      rpm -q --quiet "$package" || missing+=("$package")
    done
  elif command -v pacman >/dev/null; then
    manager=pacman
    for package in ca-certificates curl ninja python unzip zstd git rsync file; do
      pacman -Qq "$package" >/dev/null 2>&1 || missing+=("$package")
    done
  else
    echo "No apt, dnf or pacman detected. Checking the existing Linux tools."
  fi
  if (( ${#missing[@]} )); then
    if (( EUID != 0 )); then elevate=(sudo); fi
    case "$manager" in
      apt-get)
        "${elevate[@]}" apt-get update
        "${elevate[@]}" apt-get install -y --no-install-recommends "${missing[@]}" ;;
      dnf) "${elevate[@]}" dnf install -y "${missing[@]}" ;;
      pacman) "${elevate[@]}" pacman -S --needed --noconfirm "${missing[@]}" ;;
    esac
  fi
}

case "$(uname -s)-$(uname -m)" in
  Darwin-arm64)
    if [[ $1 == setup ]]; then
      command -v brew >/dev/null || fail "Install Homebrew from https://brew.sh and rerun task setup."
      echo "Preparing an x86-64 Linux VM with Lima and QEMU for the GameCube tools."
      missing=()
      for package in python3 lima lima-additional-guestagents qemu; do
        brew list --versions "$package" >/dev/null 2>&1 || missing+=("$package")
      done
      if (( ${#missing[@]} )); then brew install "${missing[@]}"; fi
    fi
    command -v limactl >/dev/null || fail "Run task setup first."
    if [[ $1 == decomp ]]; then exec python3 tools/decomp.py --vm; fi
    python3 tools/vm.py up
    exec python3 tools/vm.py exec -- python3 tools/build.py toolchain
    ;;
  Linux-x86_64)
    if [[ $1 == setup ]]; then install_linux; fi
    for cmd in python3 ninja; do
      command -v "$cmd" >/dev/null || fail "Missing $cmd. Run task setup or install it with your package manager."
    done
    if [[ $1 == decomp ]]; then exec python3 tools/decomp.py; fi
    exec python3 tools/build.py toolchain
    ;;
  *) fail "Supported platforms: x86-64 Linux and Apple Silicon macOS (arm64)." ;;
esac
