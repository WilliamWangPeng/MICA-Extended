# MICA Extended

**MICA (Microarchitecture-Independent Characterization of Applications)** - Extended with new microarchitecture-independent features.

## Overview

This project extends the original MICA tool with additional microarchitecture-independent workload characterization features. MICA is a binary instrumentation tool based on Intel Pin that collects microarchitecture-independent characteristics of programs.

## Features

### Original MICA Features (8 types)
- **ILP**: Instruction-Level Parallelism
- **ITYPES**: Instruction Type Distribution  
- **PPM**: PPM Branch Prediction
- **REG**: Register Traffic
- **STRIDE**: Data Stream Stride
- **MEMFOOTPRINT**: Memory Footprint
- **MEMSTACKDIST**: Memory Stack Distance
- **MEMSTACKDIST**: Memory Reuse Distance

### New Features Added
- **SIMD Vectorization Analysis**: Comprehensive SIMD instruction classification
  - 24 SIMD extension families (MMX, SSE, SSE2, SSE3, SSSE3, SSE4.1, SSE4.2, AVX, AVX2, FMA, AVX-512, AES-NI, etc.)
  - 5 bit widths (64-bit, 128-bit, 256-bit, 512-bit, Mixed)
  - 18 operation categories

## Quick Start

### Build
```bash
# Requires Intel Pin (Linux only)
cd $PIN_ROOT/source/tools/MICA
make
```

### Run
```bash
pin -t obj-intel64/mica.so -- ./your_program
```

## Documentation

- [README_SIMD.md](README_SIMD.md) - SIMD analysis module documentation
- [TEST_REPORT.md](TEST_REPORT.md) - Testing report
- [QUICKSTART.md](QUICKSTART.md) - Quick start guide

## GitHub Codespaces

You can also test this project using GitHub Codespaces:

1. Click **Code** → **Create codespace on main**
2. Wait for environment setup
3. Run: `bash test_scripts/full_test.sh`

## License

See [LICENSE](LICENSE) file.

## References

- Original MICA: https://github.com/boegel/MICA
- Hoste & Eeckhout, "MICA: Microarchitecture-Independent Workload Characterization"
