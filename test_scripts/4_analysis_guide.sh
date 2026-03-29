#!/bin/bash
# MICA Output Analysis Script
# Run this to analyze MICA output files

set -e

echo "========================================="
echo "MICA - Output Analysis"
echo "========================================="
echo ""

OUTPUT_DIR="${1:-./mica_results}"

if [ ! -d "$OUTPUT_DIR" ]; then
    echo "[ERROR] Output directory not found: $OUTPUT_DIR"
    exit 1
fi

echo "Analyzing files in: $OUTPUT_DIR"
echo ""

# Analyze each type of output

echo "========================================="
echo "1. Instruction Count (all_instr_pin.out)"
echo "========================================="
if [ -f "$OUTPUT_DIR"/all_instr*_pin.out ]; then
    cat "$OUTPUT_DIR"/all_instr*_pin.out
else
    echo "File not found"
fi
echo ""

echo "========================================="
echo "2. Instruction Types (itypes_pin.out)"
echo "========================================="
if [ -f "$OUTPUT_DIR"/itypes*_pin.out ]; then
    cat "$OUTPUT_DIR"/itypes*_pin.out
else
    echo "File not found"
fi
echo ""

echo "========================================="
echo "3. ILP Analysis (ilp_pin.out)"
echo "========================================="
if [ -f "$OUTPUT_DIR"/ilp*_pin.out ]; then
    cat "$OUTPUT_DIR"/ilp*_pin.out
else
    echo "File not found"
fi
echo ""

echo "========================================="
echo "4. Memory Footprint (memfootprint_pin.out)"
echo "========================================="
if [ -f "$OUTPUT_DIR"/memfootprint*_pin.out ]; then
    cat "$OUTPUT_DIR"/memfootprint*_pin.out
else
    echo "File not found"
fi
echo ""

echo "========================================="
echo "5. Memory Stack Distance (memstackdist_pin.out)"
echo "========================================="
if [ -f "$OUTPUT_DIR"/memstackdist*_pin.out ]; then
    cat "$OUTPUT_DIR"/memstackdist*_pin.out
else
    echo "File not found"
fi
echo ""

echo "========================================="
echo "6. PPM Branch Prediction (ppm_pin.out)"
echo "========================================="
if [ -f "$OUTPUT_DIR"/ppm*_pin.out ]; then
    cat "$OUTPUT_DIR"/ppm*_pin.out
else
    echo "File not found"
fi
echo ""

echo "========================================="
echo "7. Register Analysis (reg_pin.out)"
echo "========================================="
if [ -f "$OUTPUT_DIR"/reg*_pin.out ]; then
    cat "$OUTPUT_DIR"/reg*_pin.out
else
    echo "File not found"
fi
echo ""

echo "========================================="
echo "8. Stride Analysis (stride_pin.out)"
echo "========================================="
if [ -f "$OUTPUT_DIR"/stride*_pin.out ]; then
    cat "$OUTPUT_DIR"/stride*_pin.out
else
    echo "File not found"
fi
echo ""

# Generate summary
echo "========================================="
echo "SUMMARY"
echo "========================================="
echo ""
echo "Total output files: $(ls -1 "$OUTPUT_DIR"/*_pin.out 2>/dev/null | wc -l)"
echo ""
echo "File sizes:"
ls -lh "$OUTPUT_DIR"/*_pin.out 2>/dev/null || echo "No output files"
