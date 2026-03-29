#!/bin/bash
# MICA Test Runner - Step 3
# Run this to execute MICA tests

set -e

echo "========================================="
echo "MICA - Test Runner Script"
echo "========================================="
echo ""

# Configuration
PIN_ROOT="${PIN_ROOT:-/opt/pin}"
MICA_DIR="$PIN_ROOT/source/tools/MICA"
TEST_PROGRAM="./test_program"
OUTPUT_DIR="./mica_results"

# Setup paths
export PIN_ROOT="$PIN_ROOT"
export PATH="$PIN_ROOT:$PATH"

# Check prerequisites
echo "[Step 1] Checking prerequisites..."

if [ ! -d "$PIN_ROOT" ]; then
    echo "[ERROR] Intel Pin not found at $PIN_ROOT"
    exit 1
fi

if [ ! -f "$MICA_DIR/obj-intel64/mica.so" ]; then
    echo "[ERROR] MICA not built at $MICA_DIR"
    echo "[ERROR] Run setup script first: bash 2_setup_mica.sh"
    exit 1
fi

echo "[OK] Intel Pin found"
echo "[OK] MICA found"
echo ""

# Create output directory
mkdir -p "$OUTPUT_DIR"
cd "$MICA_DIR"

# Compile test program
echo "[Step 2] Compiling test program..."
gcc -O2 -o "$TEST_PROGRAM" "$MICA_DIR/../test_scripts/test_program.c" 2>/dev/null || \
gcc -O2 -o "$TEST_PROGRAM" "$HOME/MICA/test_scripts/test_program.c" 2>/dev/null || {
    echo "[ERROR] Failed to compile test program"
    exit 1
}
echo "[OK] Test program compiled"
echo ""

# Create test configs
echo "[Step 3] Creating test configurations..."

# Config 1: All analysis types
cat > "$MICA_DIR/mica_test_all.conf" << 'EOF'
analysis_type: all
interval_size: full
block_size: 6
page_size: 12
itypes_spec_file: itypes_default.spec
append_pid: yes
EOF

# Config 2: Instruction types only
cat > "$MICA_DIR/mica_test_itypes.conf" << 'EOF'
analysis_type: itypes
interval_size: full
block_size: 6
itypes_spec_file: itypes_default.spec
append_pid: yes
EOF

# Config 3: ILP
cat > "$MICA_DIR/mica_test_ilp.conf" << 'EOF'
analysis_type: ilp
interval_size: full
block_size: 6
append_pid: yes
EOF

# Config 4: Memory footprint
cat > "$MICA_DIR/mica_test_memfootprint.conf" << 'EOF'
analysis_type: memfootprint
interval_size: full
block_size: 6
page_size: 12
append_pid: yes
EOF

# Config 5: Memory stack distance
cat > "$MICA_DIR/mica_test_memstackdist.conf" << 'EOF'
analysis_type: memstackdist
interval_size: full
block_size: 6
append_pid: yes
EOF

echo "[OK] Created 5 test configurations"
echo ""

# Run tests
echo "========================================="
echo "Running MICA Tests"
echo "========================================="
echo ""

# Function to run a test
run_test() {
    local name=$1
    local config=$2
    
    echo "-------------------------------------------"
    echo "Test: $name"
    echo "Config: $config"
    echo "-------------------------------------------"
    
    # Backup original config
    cp "$MICA_DIR/mica.conf" "$MICA_DIR/mica.conf.backup"
    
    # Copy test config
    cp "$config" "$MICA_DIR/mica.conf"
    
    # Run MICA
    "$PIN_ROOT/pin" -t "$MICA_DIR/obj-intel64/mica.so" -- "$TEST_PROGRAM" 2>&1
    
    # Restore original config
    mv "$MICA_DIR/mica.conf.backup" "$MICA_DIR/mica.conf"
    
    # Move output files
    mv *_pin.out "$OUTPUT_DIR/" 2>/dev/null || true
    mv mica.log "$OUTPUT_DIR/${name}_mica.log" 2>/dev/null || true
    
    echo ""
}

# Run all tests
run_test "all_analysis" "$MICA_DIR/mica_test_all.conf"
run_test "itypes" "$MICA_DIR/mica_test_itypes.conf"
run_test "ilp" "$MICA_DIR/mica_test_ilp.conf"
run_test "memfootprint" "$MICA_DIR/mica_test_memfootprint.conf"
run_test "memstackdist" "$MICA_DIR/mica_test_memstackdist.conf"

# Display results
echo "========================================="
echo "Test Results"
echo "========================================="
echo ""
echo "Output files in: $OUTPUT_DIR"
echo ""
echo "Files generated:"
ls -lh "$OUTPUT_DIR"/*_pin.out 2>/dev/null || echo "No output files found"

echo ""
echo "========================================="
echo "Analysis of Results"
echo "========================================="
echo ""

# Analyze each output file
for file in "$OUTPUT_DIR"/*_pin.out; do
    if [ -f "$file" ]; then
        echo "--- $(basename $file) ---"
        head -20 "$file"
        echo ""
    fi
done

echo ""
echo "========================================="
echo "Testing completed!"
echo "========================================="
echo ""
echo "All output files are in: $OUTPUT_DIR"
