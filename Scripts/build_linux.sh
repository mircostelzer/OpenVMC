#!/usr/bin/env bash
set -Eeuo pipefail

# Run from any working directory
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

PRODUCTION_NAME="OpenVMC"
PROJECT_NAME="VirtualMIDIController"
BUILD_DIR="$ROOT_DIR/Builds/LinuxMakefile"
CONFIG="Release"

echo "======================================"
echo " Building $PRODUCTION_NAME ($CONFIG)"
echo "======================================"

if [[ ! -f "$BUILD_DIR/Makefile" ]]; then
    echo "ERROR: Linux Makefile not found."
    echo "Open the .jucer file in Projucer and save/generate the Linux exporter."
    exit 1
fi

# Build
make -C "$BUILD_DIR" CONFIG="$CONFIG" -j"$(nproc)"

# Expected output location for the standard JUCE Makefile exporter.
BINARY="$BUILD_DIR/build/$PROJECT_NAME"

if [[ ! -f "$BINARY" ]]; then
    echo "ERROR: Executable not found at:"
    echo "$BINARY"
    echo "Inspect the generated build directory and update this script if needed."
    exit 1
fi

echo
echo "Build completed:"
file "$BINARY"

echo
echo "Build successful."
