#!/bin/bash
# MICA One-Step Test Script
# Downloads Pin, builds MICA, and runs tests automatically
#
# Usage: bash full_test.sh

set -e

echo "================================================================================"
echo "MICA - One-Step Build and Test"
echo "================================================================================"
echo ""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Configuration
PIN_VERSION="pin-3.4-81205-gcc-linux"
MICA_SOURCE_DIR="$(cd "$(dirname "$0")/.." && pwd)"
TEST_OUTPUT_DIR="$MICA_SOURCE_DIR/test_output"

# Check prerequisites
echo "[1/6] Checking prerequisites..."

if ! command -v gcc &> /dev/null; then
    echo -e "${RED}ERROR: GCC not found${NC}"
    echo "Install with: sudo apt-get install build-essential g++ gcc make"
    exit 1
fi

if ! command -v make &> /dev/null; then
    echo -e "${RED}ERROR: Make not found${NC}"
    echo "Install with: sudo apt-get install build-essential"
    exit 1
fi

echo -e "${GREEN}Prerequisites OK${NC}"
echo ""

# Download Intel Pin
echo "[2/6] Downloading Intel Pin..."
cd /tmp

if [ -d "/opt/pin" ]; then
    echo "Pin already installed at /opt/pin"
elif [ -f "/tmp/${PIN_VERSION}.tar.gz" ]; then
    echo "Found cached Pin archive, extracting..."
    sudo tar -xzf /tmp/${PIN_VERSION}.tar.gz -C /opt/
    sudo ln -sf /opt/${PIN_VERSION} /opt/pin
else
    echo "Downloading Intel Pin (this may take a while)..."
    
    # Try multiple sources
    PIN_URLS=(
        "https://download.pin-ondemand.org/${PIN_VERSION}.tar.gz"
        "https://software.intel.com/sites/secure/All_U.S_and_Canada/MSDN/securedw/2016/06/${PIN_VERSION}.tar.gz"
    )
    
    DOWNLOADED=0
    for url in "${PIN_URLS[@]}"; do
        echo "Trying: $url"
        if curl -L -o "/tmp/${PIN_VERSION}.tar.gz" "$url" 2>/dev/null; then
            if [ -f "/tmp/${PIN_VERSION}.tar.gz" ] && [ $(stat -c%s "/tmp/${PIN_VERSION}.tar.gz" 2>/dev/null || stat -f%z "/tmp/${PIN_VERSION}.tar.gz" 2>/dev/null) -gt 10000000 ]; then
                DOWNLOADED=1
                break
            fi
        fi
    done
    
    if [ $DOWNLOADED -eq 1 ]; then
        sudo tar -xzf /tmp/${PIN_VERSION}.tar.gz -C /opt/
        sudo ln -sf /opt/${PIN_VERSION} /opt/pin
        echo -e "${GREEN}Pin downloaded and installed${NC}"
    else
        echo -e "${YELLOW}WARNING: Could not download Pin automatically${NC}"
        echo "Please download manually from: https://software.intel.com/content/www/us/en/develop/articles/pin-a-binary-instrumentation-tool-downloads"
        echo "Then extract to /opt/ and create symlink: sudo ln -sf /opt/pin-3.x-xxxxx /opt/pin"
    fi
fi

if [ -d "/opt/pin" ]; then
    ls -la /opt/pin/ | head -10
fi

echo ""

# Setup MICA
echo "[3/6] Setting up MICA..."
sudo mkdir -p /opt/pin/source/tools/MICA
sudo cp -r "$MICA_SOURCE_DIR"/* /opt/pin/source/tools/MICA/
cd /opt/pin/source/tools/MICA
ls -la
echo ""

# Create test program
echo "[4/6] Creating test program..."
cat > test_program.c << 'TESTEOF'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void memory_test(int size) {
    int *arr = (int *)malloc(size * sizeof(int));
    if (!arr) return;
    for (int i = 0; i < size; i++) arr[i] = i * 2;
    for (int i = 0; i < size/2; i++) {
        int idx = rand() % size;
        arr[idx] = arr[idx] + 1;
    }
    free(arr);
}

long long compute_test(int iterations) {
    long long sum = 0;
    for (int i = 0; i < iterations; i++) {
        sum += i * i;
        sum -= i / 2;
        sum *= (i % 3 + 1);
    }
    return sum;
}

void float_test(int iterations) {
    double a = 1.0, b = 2.0, c = 3.0;
    for (int i = 0; i < iterations; i++) {
        a = a * b + c;
        b = b * a - c;
        if (a > 1e20) a = 1.0;
    }
}

int branch_test(int threshold) {
    int count = 0;
    for (int i = 0; i < 100000; i++) {
        if (i % 3 == 0) count++;
        else if (i % 7 == 0) count--;
        else if (i < threshold) count += 2;
        else count -= 1;
    }
    return count;
}

int main(int argc, char *argv[]) {
    printf("MICA Test Program\n");
    printf("==================\n\n");
    
    printf("[1] Fibonacci test (ILP/REG)...\n");
    printf("    fib(20) = %lld\n\n", fibonacci(20));
    
    printf("[2] Memory test (MemFootprint/StackDist)...\n");
    memory_test(10000);
    memory_test(50000);
    memory_test(100000);
    printf("    Done\n\n");
    
    printf("[3] Compute test (ILP)...\n");
    printf("    Result = %lld\n\n", compute_test(50000));
    
    printf("[4] Float test (FP instructions)...\n");
    float_test(10000);
    printf("    Done\n\n");
    
    printf("[5] Branch test (PPM predictor)...\n");
    printf("    Count = %d\n\n", branch_test(50000));
    
    printf("All tests completed!\n");
    return 0;
}
TESTEOF

gcc -O2 -o test_program test_program.c
echo -e "${GREEN}Test program compiled${NC}"
./test_program
echo ""

# Create config
echo "[5/6] Creating MICA configuration..."
cat > mica.conf << 'CONFEOF'
analysis_type: all
interval_size: full
block_size: 6
page_size: 12
itypes_spec_file: itypes_default.spec
append_pid: yes
CONFEOF

# Build MICA
echo "[6/6] Building MICA..."
if [ -d "/opt/pin" ]; then
    make clean 2>/dev/null || true
    make
    
    if [ -f "obj-intel64/mica.so" ]; then
        echo -e "${GREEN}MICA built successfully!${NC}"
        ls -lh obj-intel64/mica.so
        
        echo ""
        echo "================================================================================"
        echo "Running MICA Analysis..."
        echo "================================================================================"
        
        mkdir -p "$TEST_OUTPUT_DIR"
        cd "$TEST_OUTPUT_DIR"
        
        # Create local copy of Mica and test
        sudo cp /opt/pin/source/tools/MICA/obj-intel64/mica.so .
        sudo cp /opt/pin/source/tools/MICA/mica.conf .
        sudo cp "$MICA_SOURCE_DIR/test_scripts/test_program.c" test_program.c
        gcc -O2 -o test_program test_program.c
        
        # Run MICA
        echo ""
        /opt/pin/pin -t mica.so -- ./test_program
        
        echo ""
        echo "================================================================================"
        echo "MICA Output Files Generated:"
        echo "================================================================================"
        ls -lh *_pin.out 2>/dev/null || echo "No output files (check permissions)"
        
        # Show output content
        echo ""
        echo "================================================================================"
        echo "Sample Output Content:"
        echo "================================================================================"
        for f in *_pin.out; do
            if [ -f "$f" ]; then
                echo ""
                echo "--- $f ---"
                head -20 "$f"
            fi
        done
        
    else
        echo -e "${YELLOW}Build failed - see errors above${NC}"
    fi
else
    echo -e "${YELLOW}Skipping build - Pin not installed${NC}"
fi

echo ""
echo "================================================================================"
echo "Test Complete!"
echo "================================================================================"
echo ""
echo "To run MICA manually on Linux with Pin:"
echo "  cd /opt/pin/source/tools/MICA"
echo "  pin -t obj-intel64/mica.so -- ./test_program"
echo ""
echo "Output files: $TEST_OUTPUT_DIR/"
