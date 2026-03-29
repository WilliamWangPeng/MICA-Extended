/*
 * MICA-SIMD: SIMD/Vectorization Analysis Module
 * 
 * Microarchitecture-independent SIMD instruction analysis
 * Classifies all SIMD instructions by:
 *   1. Extension family (SSE, AVX, AVX-512, etc.)
 *   2. Bit width (128-bit, 256-bit, 512-bit)
 *   3. Operation type (FP, Integer, AES, SHA, etc.)
 *   4. Instruction category (packed, scalar, horizontal, etc.)
 * 
 * Author: MICA Extended Features
 * Based on Intel x86 SIMD Architecture
 */

#ifndef MICA_SIMD_H
#define MICA_SIMD_H

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <map>
#include <set>
#include <cmath>

// x86 SIMD Extension Families
enum SIMD_Family {
    // SSE Family (128-bit)
    SIMD_SSE,         // Original SSE (72 instructions, 128-bit)
    SIMD_SSE2,        // SSE2 (144 instructions, 128-bit integer + FP)
    SIMD_SSE3,        // SSE3 (13 instructions, horizontal ops)
    SIMD_SSSE3,       // Supplemental SSE3 (32 instructions)
    SIMD_SSE4_1,      // SSE4.1 (47 instructions)
    SIMD_SSE4_2,      // SSE4.2 (7 instructions)
    
    // AVX Family (256-bit)
    SIMD_AVX,         // AVX (128/256-bit floating-point)
    SIMD_AVX2,        // AVX2 (256-bit integer)
    SIMD_FMA,         // Fused Multiply-Add (AVX, 128/256-bit)
    
    // AVX-512 Family (512-bit)
    SIMD_AVX512F,     // AVX-512 Foundation (base)
    SIMD_AVX512CD,   // AVX-512 Conflict Detection
    SIMD_AVX512BW,    // AVX-512 Byte/Word (256/512-bit)
    SIMD_AVX512DQ,    // AVX-512 DWord/QWord (512-bit)
    SIMD_AVX512VL,    // AVX-512 Vector Length (128/256/512-bit)
    SIMD_AVX512IFMA,  // AVX-512 IFMA (512-bit)
    SIMD_AVX512VBMI,  // AVX-512 VBMI (512-bit)
    
    // Other SIMD Extensions
    SIMD_MMX,         // MMX (64-bit, legacy)
    SIMD_3DNOW,       // 3DNow! (legacy, AMD)
    
    // Encryption/Hash SIMD
    SIMD_AES,         // AES-NI (128-bit)
    SIMD_CLMUL,       // PCLMULQDQ (128-bit)
    SIMD_SHA,         // SHA Extensions (256-bit)
    SIMD_RDSEED,      // RDSEED (random)
    
    // Other
    SIMD_MPX,         // Memory Protection Extensions
    SIMD_CET,         // Control-flow Enforcement Technology
    
    SIMD_UNKNOWN,      // Unknown/undetected
    SIMD_COUNT
};

// SIMD Bit Width Categories
enum SIMD_Width {
    WIDTH_64BIT,      // MMX (64-bit)
    WIDTH_128BIT,     // SSE (128-bit)
    WIDTH_256BIT,     // AVX/AVX2 (256-bit)
    WIDTH_512BIT,     // AVX-512 (512-bit)
    WIDTH_MIXED,      // Mixed (AVX can be 128/256)
    WIDTH_UNKNOWN,
    WIDTH_COUNT
};

// SIMD Operation Categories
enum SIMD_OpType {
    // Floating-Point Operations
    OP_FP_ARITH,      // FP arithmetic (+, -, *, /, sqrt, rcp, etc.)
    OP_FP_CMP,        // FP comparison
    OP_FP_CONV,       // FP conversion (int<->FP)
    OP_FP_MATH,       // FP math (sin, cos, exp, log, etc.)
    OP_FP_HADD,       // FP horizontal addition
    OP_FP_HSUB,       // FP horizontal subtraction
    
    // Integer Operations
    OP_INT_ARITH,      // Integer arithmetic (add, sub, mul, etc.)
    OP_INT_CMP,        // Integer comparison
    OP_INT_SAT,        // Saturating arithmetic
    OP_INT_ABS,        // Absolute value
    OP_INT_AVG,        // Average
    OP_INT_MINMAX,     // Min/Max
    
    // Logical/Shift Operations
    OP_LOGIC,          // AND, OR, XOR, NOT
    OP_SHIFT,          // Shift left/right
    OP_SHUFFLE,        // Shuffle, permute, blend
    OP_INSERT,         // Insert operations
    OP_EXTRACT,        // Extract operations
    
    // Move/Load/Store Operations
    OP_MOVE,           // Move operations
    OP_LOAD,           // Packed load
    OP_STORE,          // Packed store
    OP_GATHER,         // Gather/scatter (AVX2/AVX-512)
    
    // String/Comparison Operations
    OP_CMP_STR,        // String comparison (PCMPESTRI, etc.)
    OP_MASK,           // Mask operations
    
    // Encryption Operations
    OP_AES,            // AES encrypt/decrypt
    OP_CLMUL,          // Carry-less multiply
    
    // Control/State Operations
    OP_STATE,          // State management (VZERO, etc.)
    OP_NOP,            // SIMD NOP
    OP_OTHER,          // Other operations
    
    OP_UNKNOWN,
    OP_COUNT
};

// Detailed SIMD Instruction Classification
struct SIMDInstructionInfo {
    SIMD_Family family;        // Extension family
    SIMD_Width width;          // Bit width
    SIMD_OpType opType;        // Operation type
    bool isPacked;             // Packed vs Scalar
    bool isHorizontal;         // Horizontal vs Vertical
    bool isMemory;             // Memory operand present
};

// Statistics structure
struct SIMDStats {
    // Counters for each family
    UINT64 family_count[SIMD_COUNT];
    UINT64 width_count[WIDTH_COUNT];
    UINT64 optype_count[OP_COUNT];
    
    // Aggregate counters
    UINT64 total_simd_instr;
    UINT64 scalar_count;
    UINT64 packed_count;
    UINT64 horizontal_count;
    UINT64 memory_operand_count;
    
    // Cross-classification
    UINT64 fp_instr_count;      // All FP operations
    UINT64 int_instr_count;     // All integer operations
    UINT64 crypto_instr_count;  // All crypto operations
    
    // SIMD vs Total
    UINT64 total_instructions;
    
    // Per-family detail
    UINT64 sse_fp_count;        // SSE floating-point
    UINT64 sse_int_count;       // SSE integer
    UINT64 avx_fp_count;        // AVX floating-point
    UINT64 avx_int_count;       // AVX integer
    UINT64 avx512_count;        // AVX-512 total
    UINT64 aes_count;           // AES-NI
    UINT64 fma_count;           // FMA operations
    
    // Width distribution
    UINT64 mmx_count;           // 64-bit MMX
    UINT64 sse128_count;        // 128-bit SSE
    UINT64 avx256_count;        // 256-bit AVX
    UINT64 avx512_count_512;    // 512-bit AVX-512
    
    // Per-width breakdown by family
    UINT64 avx128_count;        // AVX 128-bit mode
    UINT64 avx256_count_narrow; // AVX2 256-bit
    
    // Additional metrics
    UINT64 convert_count;       // Conversion operations
    UINT64 shuffle_count;       // Shuffle operations
    UINT64 gather_count;        // Gather/Scatter
    UINT64 masked_count;        // Masked operations
};

// Global statistics instance
extern SIMDStats g_simd_stats;

// Initialize SIMD analysis
VOID SIMD_Init();

// Instrument SIMD instructions
VOID SIMD_InstrumentInstruction(INS ins);

// Analyze instruction at runtime
VOID SIMD_AnalyzeInstruction(INS ins, CONTEXT *ctxt);

// Classify SIMD instruction
SIMDInstructionInfo SIMD_ClassifyInstruction(INS ins);

// Output results
VOID SIMD_OutputResults(std::ofstream &outfile);

// Get family name string
const char* SIMD_GetFamilyName(SIMD_Family family);

// Get width name string
const char* SIMD_GetWidthName(SIMD_Width width);

// Get operation type name string
const char* SIMD_GetOpTypeName(SIMD_OpType opType);

#endif // MICA_SIMD_H
