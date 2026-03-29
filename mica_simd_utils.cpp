/*
 * MICA-SIMD: Classification and Output Implementation
 */

#include "mica_simd.h"
#include "pin.H"
#include <iostream>

using namespace std;
using namespace SIMDDatabase;

// Initialize statistics
VOID SIMD_Init() {
    memset(&g_simd_stats, 0, sizeof(SIMDStats));
}

// Get family name string
const char* SIMD_GetFamilyName(SIMD_Family family) {
    switch (family) {
        case SIMD_SSE: return "SSE";
        case SIMD_SSE2: return "SSE2";
        case SIMD_SSE3: return "SSE3";
        case SIMD_SSSE3: return "SSSE3";
        case SIMD_SSE4_1: return "SSE4.1";
        case SIMD_SSE4_2: return "SSE4.2";
        case SIMD_AVX: return "AVX";
        case SIMD_AVX2: return "AVX2";
        case SIMD_FMA: return "FMA";
        case SIMD_AVX512F: return "AVX-512F";
        case SIMD_AVX512CD: return "AVX-512CD";
        case SIMD_AVX512BW: return "AVX-512BW";
        case SIMD_AVX512DQ: return "AVX-512DQ";
        case SIMD_AVX512VL: return "AVX-512VL";
        case SIMD_AVX512IFMA: return "AVX-512IFMA";
        case SIMD_AVX512VBMI: return "AVX-512VBMI";
        case SIMD_MMX: return "MMX";
        case SIMD_3DNOW: return "3DNow";
        case SIMD_AES: return "AES-NI";
        case SIMD_CLMUL: return "PCLMULQDQ";
        case SIMD_SHA: return "SHA";
        case SIMD_RDSEED: return "RDSEED";
        case SIMD_MPX: return "MPX";
        case SIMD_CET: return "CET";
        case SIMD_UNKNOWN: return "Unknown";
        default: return "Invalid";
    }
}

// Get width name string
const char* SIMD_GetWidthName(SIMD_Width width) {
    switch (width) {
        case WIDTH_64BIT: return "64-bit";
        case WIDTH_128BIT: return "128-bit";
        case WIDTH_256BIT: return "256-bit";
        case WIDTH_512BIT: return "512-bit";
        case WIDTH_MIXED: return "Mixed(128/256)";
        case WIDTH_UNKNOWN: return "Unknown";
        default: return "Invalid";
    }
}

// Get operation type name string
const char* SIMD_GetOpTypeName(SIMD_OpType opType) {
    switch (opType) {
        case OP_FP_ARITH: return "FP-Arithmetic";
        case OP_FP_CMP: return "FP-Compare";
        case OP_FP_CONV: return "FP-Convert";
        case OP_FP_MATH: return "FP-Math";
        case OP_FP_HADD: return "FP-Horizontal-Add";
        case OP_FP_HSUB: return "FP-Horizontal-Sub";
        case OP_INT_ARITH: return "INT-Arithmetic";
        case OP_INT_CMP: return "INT-Compare";
        case OP_INT_SAT: return "INT-Saturating";
        case OP_INT_ABS: return "INT-Absolute";
        case OP_INT_AVG: return "INT-Average";
        case OP_INT_MINMAX: return "INT-MinMax";
        case OP_LOGIC: return "Logic";
        case OP_SHIFT: return "Shift";
        case OP_SHUFFLE: return "Shuffle";
        case OP_INSERT: return "Insert";
        case OP_EXTRACT: return "Extract";
        case OP_MOVE: return "Move";
        case OP_LOAD: return "Load";
        case OP_STORE: return "Store";
        case OP_GATHER: return "Gather/Scatter";
        case OP_CMP_STR: return "String-Compare";
        case OP_MASK: return "Mask";
        case OP_AES: return "AES";
        case OP_CLMUL: return "CLMUL";
        case OP_STATE: return "State";
        case OP_NOP: return "SIMD-NOP";
        case OP_OTHER: return "Other";
        case OP_UNKNOWN: return "Unknown";
        default: return "Invalid";
    }
}

// Classify SIMD instruction based on mnemonic
SIMDInstructionInfo SIMD_ClassifyInstruction(INS ins) {
    SIMDInstructionInfo info;
    info.family = SIMD_UNKNOWN;
    info.width = WIDTH_UNKNOWN;
    info.opType = OP_UNKNOWN;
    info.isPacked = false;
    info.isHorizontal = false;
    info.isMemory = INS_IsMemoryRead(ins) || INS_IsMemoryWrite(ins);
    
    string mnemonic = INS_Mnemonic(ins);
    
    // Check for MMX first (64-bit)
    if (MMX_ARITH.count(mnemonic) || MMX_MOVE.count(mnemonic) || 
        MMX_SHIFT.count(mnemonic) || MMX_LOGIC.count(mnemonic)) {
        info.family = SIMD_MMX;
        info.width = WIDTH_64BIT;
    }
    
    // Check for SSE instructions
    else if (SSE_FP_ARITH.count(mnemonic) || SSE_FP_CMP.count(mnemonic) ||
             SSE_FP_MATH.count(mnemonic) || SSE_FP_MOVE.count(mnemonic)) {
        info.family = SIMD_SSE;
        info.width = WIDTH_128BIT;
        info.isPacked = (mnemonic.find("SS") == string::npos);
    }
    
    // SSE2 instructions
    else if (SSE2_INT_ARITH.count(mnemonic) || SSE2_INT_CMP.count(mnemonic) ||
             SSE2_INT_SAT.count(mnemonic) || SSE2_INT_OTHER.count(mnemonic) ||
             SSE_FP_CONV.count(mnemonic)) {
        info.family = SIMD_SSE2;
        info.width = WIDTH_128BIT;
    }
    
    // SSE3 instructions
    else if (SSE3_INT.count(mnemonic) || mnemonic == "ADDSUBPD" || 
             mnemonic == "ADDSUBPS" || mnemonic == "MOVDDUP" ||
             mnemonic == "MOVSHDUP" || mnemonic == "MOVSLDUP" || mnemonic == "LDDQU") {
        info.family = SIMD_SSE3;
        info.width = WIDTH_128BIT;
        info.isHorizontal = (mnemonic == "HADDPD" || mnemonic == "HADDPS" ||
                           mnemonic == "HSUBPD" || mnemonic == "HSUBPS");
    }
    
    // SSSE3 instructions
    else if (SSSE3_INT.count(mnemonic) || mnemonic.find("PAB") != string::npos ||
             mnemonic.find("PSIGN") != string::npos) {
        info.family = SIMD_SSSE3;
        info.width = WIDTH_128BIT;
    }
    
    // SSE4.1 instructions
    else if (SSE41_INT_ARITH.count(mnemonic) || SSE41_INT_OTHER.count(mnemonic) ||
             SSE41_FP.count(mnemonic) || SSE41_FP_ARITH.count(mnemonic)) {
        info.family = SIMD_SSE4_1;
        info.width = WIDTH_128BIT;
    }
    
    // SSE4.2 instructions
    else if (SSE42_INT_STRING.count(mnemonic) || SSE42_CRC.count(mnemonic) ||
             SSE42_POPCNT.count(mnemonic) || mnemonic == "POPCNT") {
        info.family = SIMD_SSE4_2;
        info.width = WIDTH_128BIT;
    }
    
    // AVX instructions (V prefix)
    else if (mnemonic[0] == 'V') {
        string base_mnemonic = mnemonic.substr(1);
        
        // AVX-512 (Z/N/D/Q suffixes typically)
        if (mnemonic.find("VBMI") != string::npos || 
            (mnemonic.find("512") != string::npos)) {
            if (mnemonic.find("IFMA") != string::npos) {
                info.family = SIMD_AVX512IFMA;
                info.width = WIDTH_512BIT;
            } else if (mnemonic.find("VBMI") != string::npos) {
                info.family = SIMD_AVX512VBMI;
                info.width = WIDTH_512BIT;
            } else if (mnemonic.find("BW") != string::npos) {
                info.family = SIMD_AVX512BW;
                info.width = WIDTH_512BIT;
            } else if (mnemonic.find("DQ") != string::npos) {
                info.family = SIMD_AVX512DQ;
                info.width = WIDTH_512BIT;
            } else if (mnemonic.find("VL") != string::npos) {
                info.family = SIMD_AVX512VL;
                info.width = WIDTH_MIXED;
            } else if (mnemonic.find("CD") != string::npos) {
                info.family = SIMD_AVX512CD;
                info.width = WIDTH_512BIT;
            } else {
                info.family = SIMD_AVX512F;
                info.width = WIDTH_512BIT;
            }
        }
        // FMA instructions
        else if (mnemonic.find("FM") != string::npos) {
            info.family = SIMD_FMA;
            info.width = (mnemonic.find("256") != string::npos) ? WIDTH_256BIT : WIDTH_128BIT;
        }
        // AVX2 (256-bit integer)
        else if (AVX2_INT_ARITH.count(mnemonic) || AVX2_INT_SSE2.count(mnemonic) ||
                 AVX2_INT_SHIFT.count(mnemonic) || AVX2_INT_OTHER.count(mnemonic) ||
                 mnemonic.find("GATHER") != string::npos ||
                 mnemonic.find("SCATTER") != string::npos ||
                 mnemonic.find("VBROADCAST") != string::npos ||
                 (mnemonic.find("VPMOV") != string::npos && mnemonic.length() > 6 &&
                  isdigit(mnemonic[6]))) {
            info.family = SIMD_AVX2;
            info.width = WIDTH_256BIT;
        }
        // AVX (256-bit floating-point)
        else if (AVX_FP_ARITH.count(mnemonic) || AVX_FP_CMP.count(mnemonic) ||
                 AVX_FP_CONV.count(mnemonic) || AVX_FP_HADD.count(mnemonic) ||
                 AVX_FP_MATH.count(mnemonic) || AVX_FP_MOVE.count(mnemonic) ||
                 AVX_INT_ARITH.count(mnemonic) || AVX_INT_OTHER.count(mnemonic) ||
                 AVX_INT_CMP.count(mnemonic)) {
            info.family = SIMD_AVX;
            // Some AVX can be 128 or 256 bit
            if (mnemonic.find("128") != string::npos || 
                (mnemonic.length() > 4 && mnemonic.substr(1, 4) == "MOVL")) {
                info.width = WIDTH_128BIT;
            } else if (mnemonic.find("256") != string::npos) {
                info.width = WIDTH_256BIT;
            } else {
                info.width = WIDTH_128BIT;  // Default to 128 for AVX
            }
        }
        // Default AVX for unknown V-prefixed instructions
        else {
            info.family = SIMD_AVX;
            info.width = WIDTH_128BIT;
        }
    }
    
    // AES-NI instructions
    else if (AES_ENCRYPT.count(mnemonic) || 
             mnemonic == "AESENC" || mnemonic == "AESENCLAST" ||
             mnemonic == "AESDEC" || mnemonic == "AESDECLAST" ||
             mnemonic == "AESIMC" || mnemonic == "AESKEYGENASSIST") {
        info.family = SIMD_AES;
        info.width = WIDTH_128BIT;
    }
    
    // PCLMULQDQ
    else if (mnemonic == "PCLMULQDQ" || 
             (mnemonic.find("PCLMUL") != string::npos)) {
        info.family = SIMD_CLMUL;
        info.width = WIDTH_128BIT;
    }
    
    // SHA instructions
    else if (mnemonic.find("SHA1") != string::npos || 
             mnemonic.find("SHA256") != string::npos) {
        info.family = SIMD_SHA;
        info.width = WIDTH_256BIT;  // SHA operates on 256-bit state
    }
    
    // Operation type classification
    // Check operation type based on mnemonic
    if (info.family != SIMD_UNKNOWN) {
        // FP Arithmetic
        if (SSE_FP_ARITH.count(mnemonic) || AVX_FP_ARITH.count(mnemonic) ||
            SSE2_INT_ARITH.count(mnemonic) || AVX_INT_ARITH.count(mnemonic) ||
            AVX2_INT_ARITH.count(mnemonic)) {
            info.opType = OP_INT_ARITH;
        }
        // FP Compare
        else if (SSE_FP_CMP.count(mnemonic) || AVX_FP_CMP.count(mnemonic) ||
                 SSE2_INT_CMP.count(mnemonic) || AVX_INT_CMP.count(mnemonic) ||
                 AVX512_INT_CMP.count(mnemonic)) {
            info.opType = OP_INT_CMP;
        }
        // Logic
        else if (SSE_FP_MATH.count(mnemonic) || MMX_LOGIC.count(mnemonic) ||
                 (mnemonic.find("AND") != string::npos && mnemonic.find("N") == string::npos) ||
                 (mnemonic.find("OR") != string::npos && mnemonic.find("N") == string::npos) ||
                 (mnemonic.find("XOR") != string::npos)) {
            info.opType = OP_LOGIC;
        }
        // Move
        else if (SSE_FP_MOVE.count(mnemonic) || 
                 (mnemonic.find("MOV") != string::npos && mnemonic.find("MOVNT") == string::npos) ||
                 (mnemonic == "MOVD" || mnemonic == "MOVQ")) {
            info.opType = OP_MOVE;
        }
        // Shuffle
        else if (SHUFFLE_OPS.count(mnemonic) || mnemonic.find("SHUF") != string::npos ||
                 mnemonic.find("UNPCK") != string::npos || mnemonic.find("PERM") != string::npos) {
            info.opType = OP_SHUFFLE;
        }
        // Gather/Scatter
        else if (mnemonic.find("GATHER") != string::npos || 
                 mnemonic.find("SCATTER") != string::npos) {
            info.opType = OP_GATHER;
        }
        // AES
        else if (info.family == SIMD_AES) {
            info.opType = OP_AES;
        }
        // Convert
        else if (SSE_FP_CONV.count(mnemonic) || AVX_FP_CONV.count(mnemonic) ||
                 mnemonic.find("CVT") != string::npos) {
            info.opType = OP_FP_CONV;
        }
        // Horizontal operations
        else if (info.isHorizontal || mnemonic.find("HADD") != string::npos ||
                 mnemonic.find("HSUB") != string::npos) {
            info.opType = OP_FP_HADD;
        }
        // Default
        else {
            info.opType = OP_OTHER;
        }
    }
    
    return info;
}

// Check if instruction is SIMD
BOOL SIMD_IsSIMDInstruction(INS ins) {
    string mnemonic = INS_Mnemonic(ins);
    
    // V-prefixed (AVX/AVX2/AVX-512)
    if (mnemonic[0] == 'V') return TRUE;
    
    // SSE/SSE2/SSE3/SSE4
    if (mnemonic.substr(0, 3) == "ADD" || mnemonic.substr(0, 3) == "SUB" ||
        mnemonic.substr(0, 3) == "MUL" || mnemonic.substr(0, 3) == "DIV" ||
        mnemonic.substr(0, 3) == "MAX" || mnemonic.substr(0, 3) == "MIN" ||
        mnemonic.substr(0, 3) == "CMP" || mnemonic.substr(0, 3) == "AND" ||
        mnemonic.substr(0, 3) == "OR" || mnemonic.substr(0, 3) == "XOR" ||
        mnemonic.substr(0, 3) == "MOV" || mnemonic.substr(0, 3) == "SHU" ||
        mnemonic.substr(0, 3) == "UNP" || mnemonic.substr(0, 3) == "PER" ||
        mnemonic.substr(0, 3) == "PAD" || mnemonic.substr(0, 3) == "PSU" ||
        mnemonic.substr(0, 3) == "PCM" || mnemonic.substr(0, 3) == "PMU" ||
        mnemonic.substr(0, 3) == "PPA" || mnemonic.substr(0, 3) == "PSA" ||
        mnemonic.substr(0, 3) == "PIN" || mnemonic.substr(0, 3) == "PEX" ||
        mnemonic.substr(0, 3) == "MOV" || mnemonic.substr(0, 3) == "SQR") {
        if (mnemonic.find("PS") != string::npos || 
            mnemonic.find("PD") != string::npos ||
            mnemonic.find("SS") != string::npos ||
            mnemonic.find("SD") != string::npos ||
            mnemonic.find("PI") != string::npos ||
            mnemonic == "MOVD" || mnemonic == "MOVQ") {
            return TRUE;
        }
    }
    
    // AES-NI
    if (mnemonic.find("AES") != string::npos) return TRUE;
    
    // SHA
    if (mnemonic.find("SHA1") != string::npos || mnemonic.find("SHA256") != string::npos) return TRUE;
    
    // PCLMUL
    if (mnemonic.find("PCLMUL") != string::npos) return TRUE;
    
    // MMX
    if ((mnemonic.substr(0, 3) == "PAD" || mnemonic.substr(0, 3) == "PSU" ||
         mnemonic.substr(0, 3) == "PCM" || mnemonic.substr(0, 3) == "PMU" ||
         mnemonic.substr(0, 3) == "PPA" || mnemonic.substr(0, 3) == "PSA" ||
         mnemonic.substr(0, 3) == "PIN" || mnemonic.substr(0, 3) == "PEX" ||
         mnemonic.substr(0, 3) == "MOV" || mnemonic.substr(0, 3) == "PSH" ||
         mnemonic.substr(0, 3) == "PUN" || mnemonic.substr(0, 3) == "PACK" ||
         mnemonic.substr(0, 3) == "EMMS") &&
        (mnemonic.length() >= 4 && (mnemonic[3] >= 'B' && mnemonic[3] <= 'D' || 
         isdigit(mnemonic[3])))) {
        return TRUE;
    }
    
    // 3DNow!
    if (mnemonic.find("PI2FW") != string::npos || mnemonic.find("PF2IW") != string::npos ||
        mnemonic.find("PFADD") != string::npos || mnemonic.find("PFSUB") != string::npos ||
        mnemonic.find("PFMUL") != string::npos || mnemonic.find("PFCMP") != string::npos ||
        mnemonic.find("PFMAX") != string::npos || mnemonic.find("PFMIN") != string::npos ||
        mnemonic.find("PFRCP") != string::npos || mnemonic.find("PFRSQRT") != string::npos ||
        mnemonic.find("PFRCPIT1") != string::npos || mnemonic.find("PFRSQIT1") != string::npos ||
        mnemonic.find("PFRSQIT2") != string::npos || mnemonic.find("PMULHRW") != string::npos ||
        mnemonic.find("PSWAPD") != string::npos || mnemonic.find("PI2F") != string::npos ||
        mnemonic.find("PF2I") != string::npos) {
        return TRUE;
    }
    
    return FALSE;
}

// Instrument SIMD instruction
VOID SIMD_InstrumentInstruction(INS ins) {
    if (!SIMD_IsSIMDInstruction(ins)) {
        return;
    }
    
    SIMDInstructionInfo info = SIMD_ClassifyInstruction(ins);
    
    // Update family counts
    if (info.family < SIMD_COUNT) {
        g_simd_stats.family_count[info.family]++;
    }
    
    // Update width counts
    if (info.width < WIDTH_COUNT) {
        g_simd_stats.width_count[info.width]++;
    }
    
    // Update operation type counts
    if (info.opType < OP_COUNT) {
        g_simd_stats.optype_count[info.opType]++;
    }
    
    // Update aggregate counters
    g_simd_stats.total_simd_instr++;
    
    if (info.isPacked) {
        g_simd_stats.packed_count++;
    } else {
        g_simd_stats.scalar_count++;
    }
    
    if (info.isHorizontal) {
        g_simd_stats.horizontal_count++;
    }
    
    if (info.isMemory) {
        g_simd_stats.memory_operand_count++;
    }
    
    // Update FP vs INT counters
    if (info.opType >= OP_FP_ARITH && info.opType <= OP_FP_HSUB) {
        g_simd_stats.fp_instr_count++;
    } else if (info.opType >= OP_INT_ARITH && info.opType <= OP_INT_MINMAX) {
        g_simd_stats.int_instr_count++;
    } else if (info.opType == OP_AES || info.opType == OP_CLMUL) {
        g_simd_stats.crypto_instr_count++;
    }
    
    // Update per-family counters
    if (info.family == SIMD_MMX) {
        g_simd_stats.mmx_count++;
    }
    if (info.family == SIMD_SSE || info.family == SIMD_SSE2 || 
        info.family == SIMD_SSE3 || info.family == SIMD_SSSE3 ||
        info.family == SIMD_SSE4_1 || info.family == SIMD_SSE4_2) {
        g_simd_stats.sse128_count++;
        if (info.opType >= OP_FP_ARITH && info.opType <= OP_FP_HSUB) {
            g_simd_stats.sse_fp_count++;
        } else {
            g_simd_stats.sse_int_count++;
        }
    }
    if (info.family == SIMD_AVX) {
        if (info.width == WIDTH_128BIT) {
            g_simd_stats.avx128_count++;
        } else {
            g_simd_stats.avx256_count++;
        }
        if (info.opType >= OP_FP_ARITH && info.opType <= OP_FP_HSUB) {
            g_simd_stats.avx_fp_count++;
        } else {
            g_simd_stats.avx_int_count++;
        }
    }
    if (info.family == SIMD_AVX2) {
        g_simd_stats.avx256_count++;
        g_simd_stats.avx_int_count++;
    }
    if (info.family >= SIMD_AVX512F && info.family <= SIMD_AVX512VBMI) {
        g_simd_stats.avx512_count++;
        g_simd_stats.avx512_count_512++;
    }
    if (info.family == SIMD_AES) {
        g_simd_stats.aes_count++;
    }
    if (info.family == SIMD_FMA) {
        g_simd_stats.fma_count++;
    }
    
    // Update width distribution
    if (info.width == WIDTH_64BIT) {
        g_simd_stats.mmx_count++;
    } else if (info.width == WIDTH_128BIT) {
        g_simd_stats.sse128_count++;
    } else if (info.width == WIDTH_256BIT) {
        g_simd_stats.avx256_count++;
    } else if (info.width == WIDTH_512BIT) {
        g_simd_stats.avx512_count_512++;
    }
    
    // Update specific operation counters
    if (info.opType == OP_SHUFFLE) {
        g_simd_stats.shuffle_count++;
    }
    if (info.opType == OP_GATHER) {
        g_simd_stats.gather_count++;
    }
    if (info.opType == OP_FP_CONV) {
        g_simd_stats.convert_count++;
    }
}

// Track total instruction count
VOID SIMD_TrackTotalInstruction() {
    g_simd_stats.total_instructions++;
}

// Output results
VOID SIMD_OutputResults(ofstream &outfile) {
    // Calculate totals
    UINT64 total = g_simd_stats.total_simd_instr;
    if (total == 0) total = 1;  // Avoid division by zero
    
    // Output header
    outfile << "\n\n";
    outfile << "+++ SIMD Vectorization Analysis +++\n";
    outfile << "\n";
    
    // Summary statistics
    outfile << "=== SIMD Summary ===" << endl;
    outfile << "Total SIMD instructions: " << total << endl;
    outfile << "SIMD instruction ratio: " << fixed << setprecision(4) 
            << (double)total / g_simd_stats.total_instructions * 100 << "%" << endl;
    outfile << "Scalar SIMD instructions: " << g_simd_stats.scalar_count << endl;
    outfile << "Packed SIMD instructions: " << g_simd_stats.packed_count << endl;
    outfile << "Horizontal operations: " << g_simd_stats.horizontal_count << endl;
    outfile << "Memory operand instructions: " << g_simd_stats.memory_operand_count << endl;
    outfile << endl;
    
    // By SIMD extension family
    outfile << "=== By Extension Family ===" << endl;
    for (int i = 0; i < SIMD_COUNT; i++) {
        if (g_simd_stats.family_count[i] > 0) {
            outfile << SIMD_GetFamilyName((SIMD_Family)i) << ": " 
                    << g_simd_stats.family_count[i] << " ("
                    << fixed << setprecision(2) 
                    << (double)g_simd_stats.family_count[i] / total * 100 << "%)" << endl;
        }
    }
    outfile << endl;
    
    // By bit width
    outfile << "=== By Bit Width ===" << endl;
    for (int i = 0; i < WIDTH_COUNT; i++) {
        if (g_simd_stats.width_count[i] > 0) {
            outfile << SIMD_GetWidthName((SIMD_Width)i) << ": " 
                    << g_simd_stats.width_count[i] << " ("
                    << fixed << setprecision(2) 
                    << (double)g_simd_stats.width_count[i] / total * 100 << "%)" << endl;
        }
    }
    outfile << endl;
    
    // By operation type
    outfile << "=== By Operation Type ===" << endl;
    for (int i = 0; i < OP_COUNT; i++) {
        if (g_simd_stats.optype_count[i] > 0) {
            outfile << SIMD_GetOpTypeName((SIMD_OpType)i) << ": " 
                    << g_simd_stats.optype_count[i] << " ("
                    << fixed << setprecision(2) 
                    << (double)g_simd_stats.optype_count[i] / total * 100 << "%)" << endl;
        }
    }
    outfile << endl;
    
    // Detailed breakdown
    outfile << "=== Detailed Breakdown ===" << endl;
    outfile << "MMX (64-bit): " << g_simd_stats.mmx_count << endl;
    outfile << "SSE 128-bit (total): " << g_simd_stats.sse128_count << endl;
    outfile << "  - SSE FP: " << g_simd_stats.sse_fp_count << endl;
    outfile << "  - SSE INT: " << g_simd_stats.sse_int_count << endl;
    outfile << "AVX 128-bit: " << g_simd_stats.avx128_count << endl;
    outfile << "AVX 256-bit (total): " << g_simd_stats.avx256_count << endl;
    outfile << "  - AVX FP: " << g_simd_stats.avx_fp_count << endl;
    outfile << "  - AVX2 INT: " << g_simd_stats.avx_int_count << endl;
    outfile << "AVX-512 512-bit: " << g_simd_stats.avx512_count_512 << endl;
    outfile << "AES-NI: " << g_simd_stats.aes_count << endl;
    outfile << "FMA: " << g_simd_stats.fma_count << endl;
    outfile << endl;
    
    // Operation-specific
    outfile << "=== Operation-Specific Counts ===" << endl;
    outfile << "Shuffle/Permute: " << g_simd_stats.shuffle_count << endl;
    outfile << "Gather/Scatter: " << g_simd_stats.gather_count << endl;
    outfile << "Convert (CVT): " << g_simd_stats.convert_count << endl;
    outfile << endl;
    
    // Ratios
    outfile << "=== Key Ratios ===" << endl;
    outfile << "FP / INT ratio: " << fixed << setprecision(4) 
            << (double)g_simd_stats.fp_instr_count / (g_simd_stats.int_instr_count + 1) << endl;
    outfile << "Crypto / Total SIMD: " 
            << (double)g_simd_stats.crypto_instr_count / total * 100 << "%" << endl;
    outfile << "Packed / Scalar ratio: " 
            << (double)g_simd_stats.packed_count / (g_simd_stats.scalar_count + 1) << endl;
}
