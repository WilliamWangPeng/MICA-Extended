# MICA Testing Guide

This directory contains everything you need to build and test MICA on a Linux system.

## Quick Start

### Prerequisites
- Linux x86_64 or i686 system
- Intel Pin (download from https://software.intel.com/en-us/articles/pin-a-binary-instrumentation-tool-downloads)
- GCC/G++ compiler
- Bash shell

### Step 1: Install Dependencies

```bash
cd test_scripts
bash 1_install_dependencies.sh
```

### Step 2: Download Intel Pin

1. Go to: https://software.intel.com/en-us/articles/pin-a-binary-instrumentation-tool-downloads
2. Register (if required) and download Pin for Linux
3. Extract to `/opt/`:
   ```bash
   tar -xzf pin-*.tar.gz -C /opt/
   sudo ln -s /opt/pin-* /opt/pin
   ```

### Step 3: Setup MICA

```bash
bash 2_setup_mica.sh
```

This will:
- Copy MICA source to Pin tools directory
- Create configuration file
- Build the Pin tool

### Step 4: Run Tests

```bash
bash 3_run_tests.sh
```

This will:
- Compile the test program
- Run MICA with 5 different analysis configurations
- Generate output files in `mica_results/` directory

### Step 5: Analyze Results

```bash
bash 4_analysis_guide.sh
```

## Test Configurations

The test suite runs MICA with these configurations:

1. **all** - All analysis types at once
2. **itypes** - Instruction type classification
3. **ilp** - Instruction-Level Parallelism
4. **memfootprint** - Memory footprint analysis
5. **memstackdist** - Memory reuse distance

## Output Files

After running tests, you'll find these files in `mica_results/`:

| File | Description |
|------|-------------|
| `all_instr_*_pin.out` | Instruction counts |
| `itypes_*_pin.out` | Instruction type distribution |
| `ilp_*_pin.out` | ILP analysis results |
| `memfootprint_*_pin.out` | Memory footprint data |
| `memstackdist_*_pin.out` | Memory reuse distances |
| `ppm_*_pin.out` | Branch prediction results |
| `reg_*_pin.out` | Register analysis |
| `stride_*_pin.out` | Data stride analysis |
| `mica.log` | MICA log file |

## Understanding the Output

### Instruction Types (itypes)
Shows distribution of:
- Memory reads/writes
- Control flow instructions
- Arithmetic operations
- Floating-point operations
- Stack operations
- SSE instructions

### ILP Analysis
Shows IPC (Instructions Per Cycle) for different window sizes:
- 32, 64, 128, 256 instruction windows
- Assumes perfect caches and branch prediction

### Memory Footprint
Shows:
- Number of 64-byte blocks touched
- Number of 4KB pages touched
- Separate counts for code and data

### Memory Reuse Distance
Shows how far apart memory locations are reused:
- Organized into distance buckets
- Useful for cache analysis

## Troubleshooting

### "Pin not found"
```bash
export PIN_ROOT=/opt/pin
export PATH=$PIN_ROOT:$PATH
```

### "Permission denied"
```bash
chmod +x *.sh
sudo chown root:root /opt/pin  # if needed
```

### "Build failed"
Check that you have the required compilers:
```bash
gcc --version
g++ --version
make --version
```

## Docker Alternative

You can also test using Docker:

```dockerfile
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    build-essential g++ gcc make wget \
    && rm -rf /var/lib/apt/lists/*

# Download and extract Pin manually, then:
COPY mica /opt/pin/source/tools/MICA
WORKDIR /opt/pin/source/tools/MICA
RUN make

CMD ["/bin/bash"]
```

## Architecture Overview

```
MICA Flow:
┌──────────────┐
│  mica.conf  │
└──────┬───────┘
       │
       ▼
┌──────────────┐
│ Pin Framework│
└──────┬───────┘
       │
       ▼
┌──────────────────────────────────────┐
│        MICA Pin Tool                 │
├──────────────────────────────────────┤
│  mica.cpp - Main & Hash Table        │
│  mica_ilp.cpp - ILP Analysis        │
│  mica_itypes.cpp - Instruction Types │
│  mica_ppm.cpp - Branch Prediction    │
│  mica_reg.cpp - Register Analysis    │
│  mica_stride.cpp - Data Strides      │
│  mica_memfootprint.cpp - Mem Usage   │
│  mica_memstackdist.cpp - Reuse Dist  │
└──────────────────────────────────────┘
       │
       ▼
┌──────────────┐
│ *_pin.out    │ (Output files)
└──────────────┘
```

## References

- MICA GitHub: https://github.com/boegel/MICA
- Intel Pin: https://software.intel.com/content/www/us/en/develop/articles/pin-a-binary-instrumentation-tool.html
- Original Paper: Hoste & Eeckhout, "MICA: Microarchitecture-Independent Workload Characterization"
