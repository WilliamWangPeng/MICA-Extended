#!/bin/bash
# MICA Setup Script - Step 2
# Run after installing Intel Pin

set -e

echo "========================================="
echo "MICA - Setup Script (Step 2)"
echo "========================================="
echo ""

# Check if Pin is installed
PIN_ROOT="${PIN_ROOT:-/opt/pin}"

if [ ! -d "$PIN_ROOT" ]; then
    echo "[ERROR] Intel Pin not found at $PIN_ROOT"
    echo "[ERROR] Please install Intel Pin first"
    exit 1
fi

echo "[INFO] Using Pin from: $PIN_ROOT"
echo ""

# Setup environment
export PIN_ROOT="$PIN_ROOT"
export PATH="$PIN_ROOT:$PATH"

# Create MICA directory in Pin tools
MICA_PIN_DIR="$PIN_ROOT/source/tools/MICA"

echo "[Step 1] Creating MICA directory in Pin..."
sudo mkdir -p "$MICA_PIN_DIR"

# Copy MICA source files
MICA_SOURCE_DIR="${MICA_SOURCE_DIR:-$HOME/MICA}"
echo "[Step 2] Copying MICA source files..."
echo "Source: $MICA_SOURCE_DIR"
echo "Destination: $MICA_PIN_DIR"

if [ -d "$MICA_SOURCE_DIR" ]; then
    sudo cp -r "$MICA_SOURCE_DIR/"* "$MICA_PIN_DIR/"
else
    echo "[ERROR] MICA source not found at $MICA_SOURCE_DIR"
    echo "[ERROR] Please clone MICA repository first:"
    echo "  git clone https://github.com/boegel/MICA.git"
    exit 1
fi

# Copy config file
echo ""
echo "[Step 3] Setting up config file..."
cd "$MICA_PIN_DIR"
if [ ! -f mica.conf ]; then
    sudo cp mica.conf.example mica.conf
    echo "[INFO] Created mica.conf from example"
fi

# Build MICA
echo ""
echo "[Step 4] Building MICA..."
make clean 2>/dev/null || true
sudo make

# Check if build succeeded
if [ -f "obj-intel64/mica.so" ]; then
    echo ""
    echo "[SUCCESS] MICA built successfully!"
    echo "[INFO] Output: obj-intel64/mica.so"
else
    echo ""
    echo "[ERROR] Build failed. Check errors above."
    exit 1
fi

echo ""
echo "========================================="
echo "Setup completed!"
echo "========================================="
echo ""
echo "Next steps:"
echo "  1. bash 3_run_tests.sh"
