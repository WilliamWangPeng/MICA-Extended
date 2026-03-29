#!/bin/bash
# MICA Installation and Testing Script
# Run this on a Linux machine with x86/x86_64 architecture
#
# Usage: bash 1_install_dependencies.sh

set -e

echo "========================================="
echo "MICA - Installation & Setup Script"
echo "========================================="
echo ""

# Check if running as root (needed for some steps)
if [ "$EUID" -eq 0 ]; then
    echo "[INFO] Running as root"
else
    echo "[INFO] Not running as root - some steps may fail"
fi

# Detect OS
echo "[Step 1] Detecting system..."
if [ -f /etc/os-release ]; then
    . /etc/os-release
    echo "OS: $NAME $VERSION"
else
    echo "OS: Unknown"
fi

# Check architecture
echo ""
echo "[Step 2] Checking architecture..."
ARCH=$(uname -m)
echo "Architecture: $ARCH"
if [ "$ARCH" != "x86_64" ] && [ "$ARCH" != "i686" ] && [ "$ARCH" != "i386" ]; then
    echo "[ERROR] MICA only supports x86/x86_64 architectures"
    exit 1
fi

# Install required packages
echo ""
echo "[Step 3] Installing required packages..."

if command -v apt-get &> /dev/null; then
    echo "Using apt-get..."
    sudo apt-get update
    sudo apt-get install -y build-essential g++ gcc make wget curl
    
elif command -v yum &> /dev/null; then
    echo "Using yum..."
    sudo yum groupinstall -y "Development Tools"
    sudo yum install -y gcc gcc-c++ make wget
    
elif command -v dnf &> /dev/null; then
    echo "Using dnf..."
    sudo dnf groupinstall -y "Development Tools"
    sudo dnf install -y gcc gcc-c++ make wget
    
elif command -v pacman &> /dev/null; then
    echo "Using pacman..."
    sudo pacman -Sy --noconfirm base-devel wget
    
else
    echo "[ERROR] Unsupported package manager. Please install build-essential, g++, make manually."
    exit 1
fi

# Verify installations
echo ""
echo "[Step 4] Verifying installations..."
command -v gcc && gcc --version | head -1
command -v g++ && g++ --version | head -1
command -v make && make --version | head -1

echo ""
echo "[Step 5] Downloading Intel Pin..."
PIN_DIR="/opt/pin"

if [ -d "$PIN_DIR" ]; then
    echo "[INFO] Intel Pin already exists at $PIN_DIR"
else
    echo "[INFO] Downloading Intel Pin 3.11 (last tested version)..."
    sudo mkdir -p /opt
    cd /tmp
    
    # Try to download Pin (this URL may change, check Intel website)
    PIN_VERSION="pin-3.11-98198-g0d0c92f4f"
    PIN_ARCHIVE="${PIN_VERSION}.tar.gz"
    
    # Alternative: Download from alternative sources or use pinplay
    # The official Intel Pin can be obtained from:
    # https://software.intel.com/en-us/articles/pin-a-binary-instrumentation-tool-downloads
    
    echo "[WARNING] Intel Pin requires registration at Intel website."
    echo "[WARNING] Download from: https://software.intel.com/en-us/articles/pin-a-binary-instrumentation-tool-downloads"
    echo "[WARNING] Save as: $PIN_ARCHIVE"
    echo ""
    echo "After downloading, run:"
    echo "  tar -xzf $PIN_ARCHIVE -C /opt"
    echo "  sudo ln -s /opt/$PIN_VERSION /opt/pin"
fi

echo ""
echo "========================================="
echo "Installation script completed!"
echo "========================================="
echo ""
echo "Next steps:"
echo "  1. Download Intel Pin from Intel website"
echo "  2. Extract to /opt/"
echo "  3. Run: bash 2_setup_mica.sh"
