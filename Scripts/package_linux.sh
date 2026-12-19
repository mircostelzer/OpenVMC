#!/usr/bin/env bash
set -Eeuo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

PROJECT_NAME="VirtualMIDIController"
VERSION="${1:?Usage: package-linux.sh VERSION}"

BINARY="$ROOT_DIR/Builds/LinuxMakefile/build/$PROJECT_NAME"
DIST_DIR="$ROOT_DIR/Dist"
PACKAGE_DIR="$DIST_DIR/${PROJECT_NAME}-linux-x64"

if [[ ! -f "$BINARY" ]]; then
    echo "ERROR: Build not found. Run build-linux.sh first."
    exit 1
fi

rm -rf "$PACKAGE_DIR"
mkdir -p "$PACKAGE_DIR"

# Executable
install -m 755 "$BINARY" "$PACKAGE_DIR/$PROJECT_NAME"

# Include documentation if present
[[ ! -f "$ROOT_DIR/README.md" ]] || \
    cp "$ROOT_DIR/README.md" "$PACKAGE_DIR/"

[[ ! -f "$ROOT_DIR/LICENSE" ]] || \
    cp "$ROOT_DIR/LICENSE" "$PACKAGE_DIR/"

# Include external resources if your application needs them.
if [[ -d "$ROOT_DIR/Resources" ]]; then
    cp -r "$ROOT_DIR/Resources" "$PACKAGE_DIR/"
fi

# Dependency report: useful when testing on another Linux machine.
ldd "$BINARY" > "$PACKAGE_DIR/dependencies.txt"

# Check for missing linked libraries.
if grep -q "not found" "$PACKAGE_DIR/dependencies.txt"; then
    echo "ERROR: Some shared libraries are missing."
    cat "$PACKAGE_DIR/dependencies.txt"
    exit 1
fi

ARCHIVE="$DIST_DIR/${PROJECT_NAME}-${VERSION}-linux-x64.tar.gz"

mkdir -p "$DIST_DIR"
tar -czf "$ARCHIVE" -C "$DIST_DIR" "$(basename "$PACKAGE_DIR")"

echo "Linux package created:"
echo "$ARCHIVE"
