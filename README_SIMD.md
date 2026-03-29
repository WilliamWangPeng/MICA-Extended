# MICA-SIMD: SIMD Vectorization Analysis Module

## Overview

This module extends MICA with comprehensive SIMD (Single Instruction Multiple Data) instruction classification and analysis.

## Features

### SIMD Extension Families Covered

| Extension | Bit Width | Description |
|-----------|-----------|-------------|
| **MMX** | 64-bit | Legacy SIMD (1997) |
| **SSE** | 128-bit | Streaming SIMD Extensions (1999) |
| **SSE2** | 128-bit | SSE with integer and FP support (2001) |
| **SSE3** | 128-bit | Supplemental SSE3 (2004) |
| **SSSE3** | 128-bit | Supplemental SSE3 (2006) |
| **SSE4.1** | 128-bit | SSE4 subset 1 (2007) |
| **SSE4.2** | 128-bit | SSE4 subset 2 (2008) |
| **AVX** | 256-bit | Advanced Vector Extensions (2011) |
| **AVX2** | 256-bit | AVX with integer support (2013) |
| **FMA** | 256-bit | Fused Multiply-Add (2013) |
| **AVX-512F** | 512-bit | AVX-512 Foundation (2016) |
| **AVX-512BW** | 512-bit | AVX-512 Byte/Word (2016) |
| **AVX-512DQ** | 512-bit | AVX-512 DWord/QWord (2016) |
| **AVX-512VL** | 512-bit | AVX-512 Vector Length (2016) |
| **AVX-512IFMA** | 512-bit | AVX-512 IFMA (2017) |
| **AVX-512VBMI** | 512-bit | AVX-512 VBMI (2017) |
| **AES-NI** | 128-bit | AES Encryption Instructions (2010) |
| **PCLMULQDQ** | 128-bit | Carry-less Multiply (2010) |
| **SHA** | 256-bit | SHA Extensions (2017) |

### Operation Categories

| Category | Description |
|----------|-------------|
| FP-Arithmetic | ADD, SUB, MUL, DIV, SQRT, MAX, MIN |
| FP-Compare | CMP, COMIS, UCOMIS |
| FP-Convert | CVT, CVTT |
| FP-Move | MOVAPS, MOVUPS, VMOVAPS |
| FP-Horizontal | HADD, HSUB, ADDSUB |
| INT-Arithmetic | PADD, PSUB, PMUL, PMADD |
| INT-Compare | PCMPEQ, PCMPGT |
| INT-Pack | PACKSS, PACKUS |
| INT-Shift | PSLL, PSRL, PSRA |
| INT-Logical | PAND, POR, PXOR |
| Shuffle | SHUF, UNPCK, PERM |
| Broadcast | VBROADCAST |
| Gather/Scatter | VGATHER, VSCATTER |
| AES | AESENC, AESDEC |
| CLMUL | PCLMULQDQ |
| SHA | SHA1, SHA256 |

## Compilation

```bash
# Standard MICA compilation (includes SIMD module)
cd $PIN_ROOT/source/tools/MICA
make clean
make

# Or compile individually
g++ -shared -fPIC -I$PIN_ROOT/source/include/pin \
    -I$PIN_ROOT/source/include/pin/gen \
    mica_simd_final.cpp -o mica_simd.so
```

## Usage

```bash
# Run SIMD analysis
pin -t obj-intel64/mica_simd.so -- ./your_program

# View results
cat simd_vectorization_pin.out
```

## Output Format

```
=============================================================
           SIMD Vectorization Analysis Results
=============================================================

=== Summary ===
Total Instructions:    1000000
SIMD Instructions:    150000
SIMD Ratio:           15.00%
Packed Instructions:  149000 (99.33%)
Scalar Instructions:    1000 (0.67%)
Memory Operands:       45000 (30.00%)

=== By Extension Family ===
           MMX:       0 (0.00%)
           SSE:    50000 (33.33%)
          SSE2:    40000 (26.67%)
          SSE3:     5000 (3.33%)
        SSSE3:     3000 (2.00%)
        SSE4.1:    10000 (6.67%)
        SSE4.2:     2000 (1.33%)
           AVX:    15000 (10.00%)
          AVX2:    10000 (6.67%)
           FMA:     8000 (5.33%)
     AVX-512F:     3000 (2.00%)
     AVX-512BW:    2000 (1.33%)
       AES-NI:     1000 (0.67%)
      PCLMULQDQ:     500 (0.33%)
            SHA:     500 (0.33%)

=== By Bit Width ===
    64-bit (MMX):       0 (0.00%)
   128-bit (SSE):   110000 (73.33%)
   256-bit (AVX):    33000 (22.00%)
   512-bit (AVX-512):   5000 (3.33%)

=== Key Ratios ===
FP / Total SIMD:    45.00%
INT / Total SIMD:   50.00%
Crypto / Total:       1.33%
FP / INT Ratio:     0.90
Packed / Scalar:   149.00
```

## Microarchitecture-Independent Features

This module provides **truly microarchitecture-independent** SIMD features:

1. **SIMD Extension Usage** - Which SIMD instruction sets are used
2. **Vector Width Distribution** - 64/128/256/512-bit instruction mix
3. **Operation Type Distribution** - FP vs INT vs Crypto ratio
4. **Packed vs Scalar Ratio** - Use of packed vs scalar SIMD instructions
5. **Horizontal Operations** - HADD/HSUB frequency (cache-unfriendly pattern)

## Integration with MICA

To use SIMD analysis alongside other MICA analyses:

1. Build with SIMD module:
   ```bash
   make
   ```

2. Run with full MICA:
   ```bash
   pin -t obj-intel64/mica.so -- ./program
   cat simd_vectorization_pin.out
   ```

## References

- Intel 64 and IA-32 Architectures Software Developer's Manual Vol. 2
- AMD Architecture Programmer's Manual Vol. 3
- Intel AVX-512 Architecture Specification
