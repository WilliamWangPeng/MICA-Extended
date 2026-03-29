/*
 * MICA-SIMD: SIMD Vectorization Analysis Module
 * =============================================
 * 
 * Comprehensive SIMD instruction classification for x86/x86_64
 * 
 * SIMD Extensions Covered:
 * - MMX (64-bit)
 * - SSE, SSE2, SSE3, SSSE3, SSE4.1, SSE4.2 (128-bit)
 * - AVX, AVX2, FMA (256-bit)
 * - AVX-512: F, CD, BW, DQ, VL, IFMA, VBMI (512-bit)
 * - AES-NI, PCLMULQDQ, SHA Extensions
 * 
 * Usage:
 *   pin -t mica_simd.so -- <program>
 */

#include <map>
#include <set>
#include <string>
#include <iomanip>
#include <iostream>
#include <fstream>
#include "pin.H"

using namespace std;

//=============================================================================
// SIMD Extension Families
//=============================================================================
enum SIMD_Family {
    FAM_MMX = 0,
    FAM_3DNOW,
    FAM_SSE,
    FAM_SSE2,
    FAM_SSE3,
    FAM_SSSE3,
    FAM_SSE4A,
    FAM_SSE41,
    FAM_SSE42,
    FAM_AVX,
    FAM_XOP,
    FAM_FMA4,
    FAM_FMA,
    FAM_AVX2,
    FAM_F16C,
    FAM_AVX512F,
    FAM_AVX512CD,
    FAM_AVX512BW,
    FAM_AVX512DQ,
    FAM_AVX512VL,
    FAM_AVX512IFMA,
    FAM_AVX512VBMI,
    FAM_AES,
    FAM_CLMUL,
    FAM_SHA,
    FAM_OTHER,
    FAM_COUNT
};

// SIMD Bit Width
enum SIMD_Width {
    WID_64BIT = 0,
    WID_128BIT,
    WID_256BIT,
    WID_512BIT,
    WID_MIXED,
    WID_COUNT
};

// SIMD Operation Categories
enum SIMD_Category {
    CAT_FP_ARITH = 0,
    CAT_FP_COMPARE,
    CAT_FP_CONVERT,
    CAT_FP_MOVE,
    CAT_FP_HORIZONTAL,
    CAT_INT_ARITH,
    CAT_INT_COMPARE,
    CAT_INT_PACK,
    CAT_INT_SHIFT,
    CAT_INT_LOGICAL,
    CAT_SHUFFLE,
    CAT_BROADCAST,
    CAT_GATHER_SCATTER,
    CAT_AES,
    CAT_CLMUL,
    CAT_SHA,
    CAT_MASK,
    CAT_MOVE,
    CAT_OTHER,
    CAT_COUNT
};

// Statistics
struct SIMDStats {
    UINT64 family[FAM_COUNT] = {0};
    UINT64 width[WID_COUNT] = {0};
    UINT64 category[CAT_COUNT] = {0};
    UINT64 total_simd = 0;
    UINT64 total_instructions = 0;
    UINT64 scalar_count = 0;
    UINT64 packed_count = 0;
    UINT64 memory_operand_count = 0;
    UINT64 fp_total = 0;
    UINT64 int_total = 0;
    UINT64 crypto_total = 0;
};

SIMDStats g_stats;

//=============================================================================
// SIMD Instruction Database
//=============================================================================
namespace DB {

// SSE FP Arithmetic
inline bool isSSE_FP_ARITH(const string& m) {
    return m == "ADDPS" || m == "ADDSS" || m == "ADDPD" || m == "ADDSD" ||
           m == "SUBPS" || m == "SUBSS" || m == "SUBPD" || m == "SUBSD" ||
           m == "MULSS" || m == "MULPS" || m == "MULSD" || m == "MULPD" ||
           m == "DIVSS" || m == "DIVPS" || m == "DIVSD" || m == "DIVPD" ||
           m == "SQRTSS" || m == "SQRTPS" || m == "SQRTSD" || m == "SQRTPD" ||
           m == "MAXSS" || m == "MAXPS" || m == "MAXSD" || m == "MAXPD" ||
           m == "MINSS" || m == "MINPS" || m == "MINSD" || m == "MINPD" ||
           m == "RCPSS" || m == "RCPPS" || m == "RSQRTSS" || m == "RSQRTPS";
}

// SSE FP Compare
inline bool isSSE_FP_CMP(const string& m) {
    return (m.substr(0, 3) == "CMP" && 
           (m.find("PS") != string::npos || m.find("PD") != string::npos ||
            m.find("SS") != string::npos || m.find("SD") != string::npos)) ||
           m == "COMISS" || m == "COMISD" || m == "UCOMISS" || m == "UCOMISD";
}

// SSE FP Move
inline bool isSSE_FP_MOVE(const string& m) {
    return m == "MOVAPS" || m == "MOVUPS" || m == "MOVLPS" || m == "MOVHPS" ||
           m == "MOVHLPS" || m == "MOVLHPS" || m == "MOVAPD" || m == "MOVUPD" ||
           m == "MOVLPD" || m == "MOVHPD" || m == "MOVHLPD" || m == "MOVLHPD" ||
           m == "MOVSS" || m == "MOVSD" || m == "MOVMSKPS" || m == "MOVMSKPD";
}

// SSE2 Integer Arithmetic
inline bool isSSE2_INT_ARITH(const string& m) {
    return (m.substr(0, 3) == "PAD" || m.substr(0, 3) == "PSU" ||
            m.substr(0, 3) == "PMU" || m.substr(0, 3) == "PPA" ||
            m.substr(0, 3) == "PSA" || m.substr(0, 3) == "PCM") &&
           (m.find("B") != string::npos || m.find("W") != string::npos || 
            m.find("D") != string::npos || m.find("Q") != string::npos);
}

// SSE Integer Compare
inline bool isSSE_INT_CMP(const string& m) {
    return m.substr(0, 3) == "PCM" || m.substr(0, 3) == "PCMP";
}

// SSE Integer Shift
inline bool isSSE2_INT_SHIFT(const string& m) {
    return (m.substr(0, 3) == "PSL" || m.substr(0, 3) == "PSR") &&
           (m.find("LW") != string::npos || m.find("LD") != string::npos ||
            m.find("QW") != string::npos || m.find("AW") != string::npos);
}

// SSE2 Integer Logic
inline bool isSSE2_INT_LOGIC(const string& m) {
    return m == "PAND" || m == "PANDN" || m == "POR" || m == "PXOR";
}

// SSE2 Integer Move/Pack
inline bool isSSE2_INT_MOVE(const string& m) {
    return m == "MOVD" || m == "MOVQ" || m == "MOVDQA" || m == "MOVDQU" ||
           m == "PACKSSWB" || m == "PACKSSDW" || m == "PACKUSWB" || m == "PACKUSDW" ||
           (m.substr(0, 4) == "PUNPCK" && 
            (m.find("BW") != string::npos || m.find("WD") != string::npos ||
             m.find("DQ") != string::npos));
}

// SSE3
inline bool isSSE3(const string& m) {
    return m == "ADDSUBPD" || m == "ADDSUBPS" ||
           m == "HADDPD" || m == "HADDPS" || m == "HSUBPD" || m == "HSUBPS" ||
           m == "MOVDDUP" || m == "MOVSHDUP" || m == "MOVSLDUP" || m == "LDDQU";
}

// SSSE3
inline bool isSSSE3(const string& m) {
    return m == "PABSB" || m == "PABSW" || m == "PABSD" ||
           m == "PHADDW" || m == "PHADDD" || m == "PHADDUBSW" || m == "PHADDSW" ||
           m == "PHSUBW" || m == "PHSUBD" || m == "PHSUBSW" ||
           m == "PMADDUBSW" || m == "PMULHRSW" ||
           m == "PSHUFB" || m == "PSIGNB" || m == "PSIGNW" || m == "PSIGND" ||
           m == "PALIGNR";
}

// SSE4.1
inline bool isSSE41(const string& m) {
    return m == "PMULLD" || m == "PMULDQ" ||
           m == "PMINSB" || m == "PMINSW" || m == "PMINUB" || m == "PMINUW" ||
           m == "PMAXSB" || m == "PMAXSW" || m == "PMAXUB" || m == "PMAXUW" ||
           m == "PMINSD" || m == "PMINUD" || m == "PMAXSD" || m == "PMAXUD" ||
           m == "ROUNDPS" || m == "ROUNDPD" || m == "ROUNDSS" || m == "ROUNDSD" ||
           m == "BLENDPS" || m == "BLENDPD" || m == "BLENDVPS" || m == "BLENDVPD" ||
           m == "DPPD" || m == "DPPS" ||
           m == "MPSADBW" || m == "PHMINPOSUW" ||
           m == "PTEST" || m == "PCMPESTRI" || m == "PCMPISTRI";
}

// SSE4.2
inline bool isSSE42(const string& m) {
    return m == "CRC32" || m == "POPCNT" ||
           m == "PCMPESTRM" || m == "PCMPISTRM";
}

// AVX FP
inline bool isAVX_FP(const string& m) {
    if (m[0] != 'V') return false;
    string base = m.substr(1);
    return (base.substr(0, 3) == "ADD" || base.substr(0, 3) == "SUB" ||
            base.substr(0, 3) == "MUL" || base.substr(0, 3) == "DIV" ||
            base.substr(0, 3) == "MAX" || base.substr(0, 3) == "MIN" ||
            base.substr(0, 3) == "SQR" || base.substr(0, 3) == "RED" ||
            base.substr(0, 3) == "RCP" || base.substr(0, 3) == "RSQ") &&
           (base.find("PS") != string::npos || base.find("PD") != string::npos ||
            base.find("SS") != string::npos || base.find("SD") != string::npos);
}

// AVX FP Move
inline bool isAVX_FP_MOVE(const string& m) {
    if (m[0] != 'V') return false;
    string base = m.substr(1);
    return base == "MOVAPS" || base == "MOVUPS" || base == "MOVAPD" || base == "MOVUPD" ||
           base == "MOVSS" || base == "MOVSD" || base == "MOVHLPS" || base == "MOVLHPS" ||
           base == "MOVLPS" || base == "MOVHPS" || base == "MOVLPD" || base == "MOVHPD" ||
           base == "MOVMSKPS" || base == "MOVMSKPD" ||
           base == "BROADCASTSS" || base == "BROADCASTSD" ||
           base == "INSERTF128" || base == "EXTRACTF128";
}

// AVX Integer
inline bool isAVX_INT(const string& m) {
    if (m[0] != 'V') return false;
    string base = m.substr(1);
    return (base.substr(0, 3) == "PAD" || base.substr(0, 3) == "PSU" ||
            base.substr(0, 3) == "PMU" || base.substr(0, 3) == "PPA" ||
            base.substr(0, 3) == "PSA" || base.substr(0, 3) == "PCM" ||
            base.substr(0, 3) == "PIN" || base.substr(0, 3) == "PEX");
}

// AVX Shuffle
inline bool isAVX_SHUFFLE(const string& m) {
    if (m[0] != 'V') return false;
    string base = m.substr(1);
    return base == "SHUFPS" || base == "SHUFPD" ||
           base == "UNPCKHPS" || base == "UNPCKLPS" ||
           base == "UNPCKHPD" || base == "UNPCKLPD" ||
           base == "PERMILPS" || base == "PERMILPD" ||
           base == "PERMD" || base == "PERMPD" || base == "PERMQ" || base == "PERMPS" ||
           base == "PERM2I128" || base == "SHUFFLEPS" || base == "SHUFFLEPD" ||
           base == "INSERTPS" || base == "EXTRACTPS";
}

// AVX2
inline bool isAVX2(const string& m) {
    if (m[0] != 'V') return false;
    string base = m.substr(1);
    return base == "PGATHERDD" || base == "PGATHERDQ" ||
           base == "PGATHERQD" || base == "PGATHERQQ" ||
           base == "GATHERDPS" || base == "GATHERDPD" ||
           base == "GATHERQPS" || base == "GATHERQPD" ||
           base == "SCATTERDPD" || base == "SCATTERDPS" ||
           base == "SCATTERQPD" || base == "SCATTERQPS" ||
           base == "BROADCASTI128" || base == "BROADCASTF128" ||
           (base.substr(0, 6) == "PBROAD" && 
            (base.find("I32") != string::npos || base.find("I64") != string::npos ||
             base.find("F32") != string::npos || base.find("F64") != string::npos)) ||
           base == "INSERTI128" || base == "EXTRACTI128" ||
           base == "PCONFLICTD" || base == "PCONFLICTQ" ||
           base == "LZCNTD" || base == "LZCNTQ";
}

// FMA
inline bool isFMA(const string& m) {
    if (m[0] != 'V') return false;
    return m.find("FMADD") != string::npos ||
           m.find("FMSUB") != string::npos ||
           m.find("FNMADD") != string::npos ||
           m.find("FNMSUB") != string::npos;
}

// AVX-512
inline bool isAVX512(const string& m) {
    if (m[0] != 'V') return false;
    return m.find("512") != string::npos ||
           (m.find("VBROADCAST") != string::npos && m.length() > 12) ||
           m.find("VBMI") != string::npos ||
           m.find("IFMA") != string::npos;
}

// AES-NI
inline bool isAES(const string& m) {
    return m == "AESENC" || m == "AESENCLAST" || m == "AESENC128KL" || m == "AESENC256KL" ||
           m == "AESIMC" || m == "AESKEYGENASSIST" ||
           m == "AESDEC" || m == "AESDECLAST" || m == "AESDEC128KL" || m == "AESDECLAST256KL" ||
           m == "VAESENC" || m == "VAESENCLAST" ||
           m == "VAESDEC" || m == "VAESDECLAST";
}

// PCLMULQDQ
inline bool isCLMUL(const string& m) {
    return m == "PCLMULQDQ" || m == "VPCLMULQDQ";
}

// SHA
inline bool isSHA(const string& m) {
    return m.find("SHA1") != string::npos || m.find("SHA256") != string::npos;
}

// MMX
inline bool isMMX(const string& m) {
    return (m.substr(0, 3) == "PAD" || m.substr(0, 3) == "PSU" ||
            m.substr(0, 3) == "PCM" || m.substr(0, 3) == "PMU" ||
            m.substr(0, 3) == "PPA" || m.substr(0, 3) == "PSA" ||
            m.substr(0, 3) == "PIN" || m.substr(0, 3) == "PEX" ||
            m == "MOVD" || m == "MOVQ" || m == "EMMS");
}

} // namespace DB

//=============================================================================
// Classification Functions
//=============================================================================

SIMD_Family ClassifyFamily(const string& m) {
    if (m.empty()) return FAM_OTHER;
    
    // V-prefixed (AVX/AVX2/AVX-512)
    if (m[0] == 'V') {
        if (DB::isAVX512(m)) {
            if (m.find("BW") != string::npos) return FAM_AVX512BW;
            if (m.find("DQ") != string::npos) return FAM_AVX512DQ;
            if (m.find("VL") != string::npos) return FAM_AVX512VL;
            if (m.find("IFMA") != string::npos) return FAM_AVX512IFMA;
            if (m.find("VBMI") != string::npos) return FAM_AVX512VBMI;
            if (m.find("CD") != string::npos) return FAM_AVX512CD;
            return FAM_AVX512F;
        }
        if (DB::isFMA(m)) return FAM_FMA;
        if (DB::isAVX2(m)) return FAM_AVX2;
        if (DB::isAVX_FP(m) || DB::isAVX_INT(m) || DB::isAVX_SHUFFLE(m) || DB::isAVX_FP_MOVE(m)) {
            return FAM_AVX;
        }
        return FAM_AVX;
    }
    
    // AES-NI
    if (DB::isAES(m)) return FAM_AES;
    
    // PCLMUL
    if (DB::isCLMUL(m)) return FAM_CLMUL;
    
    // SHA
    if (DB::isSHA(m)) return FAM_SHA;
    
    // SSE4.2
    if (DB::isSSE42(m)) return FAM_SSE42;
    
    // SSE4.1
    if (DB::isSSE41(m)) return FAM_SSE41;
    
    // SSSE3
    if (DB::isSSSE3(m)) return FAM_SSSE3;
    
    // SSE3
    if (DB::isSSE3(m)) return FAM_SSE3;
    
    // SSE2 integer
    if (DB::isSSE2_INT_ARITH(m) || DB::isSSE2_INT_MOVE(m) || 
        DB::isSSE2_INT_LOGIC(m) || DB::isSSE2_INT_SHIFT(m) ||
        DB::isSSE_INT_CMP(m)) return FAM_SSE2;
    
    // SSE FP
    if (DB::isSSE_FP_ARITH(m) || DB::isSSE_FP_CMP(m) || DB::isSSE_FP_MOVE(m)) return FAM_SSE;
    
    // MMX
    if (DB::isMMX(m)) return FAM_MMX;
    
    return FAM_OTHER;
}

SIMD_Width ClassifyWidth(SIMD_Family fam, const string& m) {
    switch (fam) {
        case FAM_MMX: return WID_64BIT;
        case FAM_SSE: case FAM_SSE2: case FAM_SSE3: 
        case FAM_SSSE3: case FAM_SSE41: case FAM_SSE42: case FAM_AES: case FAM_CLMUL:
            return WID_128BIT;
        case FAM_AVX: case FAM_FMA:
            // Some AVX can be 128 or 256
            if (m.length() > 5 && m.substr(m.length()-3) == "128") return WID_128BIT;
            return WID_128BIT; // Default
        case FAM_AVX2: return WID_256BIT;
        case FAM_AVX512F: case FAM_AVX512CD: case FAM_AVX512BW: 
        case FAM_AVX512DQ: case FAM_AVX512VL: case FAM_AVX512IFMA: case FAM_AVX512VBMI:
            return WID_512BIT;
        default: return WID_MIXED;
    }
}

SIMD_Category ClassifyCategory(SIMD_Family fam, const string& m) {
    // FP operations
    if (fam == FAM_SSE || fam == FAM_AVX || fam == FAM_AVX2 || fam == FAM_AVX512F) {
        if (m.find("ADD") != string::npos || m.find("SUB") != string::npos ||
            m.find("MUL") != string::npos || m.find("DIV") != string::npos ||
            m.find("SQRT") != string::npos)
            return CAT_FP_ARITH;
        if (m.find("CMP") != string::npos || m == "COMISS" || m == "COMISD")
            return CAT_FP_COMPARE;
        if (m.find("CVT") != string::npos || m.find("CVTT") != string::npos)
            return CAT_FP_CONVERT;
        if (m.find("MOV") != string::npos && m.find("MASK") == string::npos)
            return CAT_FP_MOVE;
        if (m.find("HADD") != string::npos || m.find("HSUB") != string::npos ||
            m.find("ADDSUB") != string::npos)
            return CAT_FP_HORIZONTAL;
    }
    
    // Integer operations
    if (fam == FAM_SSE2 || fam == FAM_SSE41 || fam == FAM_AVX2) {
        if (m.find("ADD") != string::npos || m.find("SUB") != string::npos ||
            m.find("MUL") != string::npos)
            return CAT_INT_ARITH;
        if (m.find("PCM") != string::npos || m == "PTEST")
            return CAT_INT_COMPARE;
        if (m.find("PACK") != string::npos)
            return CAT_INT_PACK;
        if (m.find("PSLL") != string::npos || m.find("PSRL") != string::npos ||
            m.find("PSRA") != string::npos)
            return CAT_INT_SHIFT;
        if (m == "PAND" || m == "POR" || m == "PXOR" || m == "PANDN")
            return CAT_INT_LOGICAL;
    }
    
    // Shuffle/Broadcast
    if (m.find("SHUF") != string::npos || m.find("UNPCK") != string::npos ||
        m.find("PERM") != string::npos || m.find("BROADCAST") != string::npos ||
        m.find("INSERT") != string::npos || m.find("EXTRACT") != string::npos)
        return CAT_SHUFFLE;
    
    // Gather/Scatter
    if (m.find("GATHER") != string::npos || m.find("SCATTER") != string::npos)
        return CAT_GATHER_SCATTER;
    
    // AES
    if (fam == FAM_AES) return CAT_AES;
    
    // CLMUL
    if (fam == FAM_CLMUL) return CAT_CLMUL;
    
    // SHA
    if (fam == FAM_SHA) return CAT_SHA;
    
    // Move
    if (m.find("MOV") != string::npos) return CAT_MOVE;
    
    return CAT_OTHER;
}

//=============================================================================
// String Conversion
//=============================================================================

const char* FamilyName(SIMD_Family f) {
    static const char* names[] = {
        "MMX", "3DNow", "SSE", "SSE2", "SSE3", "SSSE3", "SSE4A",
        "SSE4.1", "SSE4.2", "AVX", "XOP", "FMA4", "FMA", "AVX2",
        "F16C", "AVX-512F", "AVX-512CD", "AVX-512BW", "AVX-512DQ",
        "AVX-512VL", "AVX-512IFMA", "AVX-512VBMI",
        "AES-NI", "PCLMULQDQ", "SHA", "Other"
    };
    return names[f];
}

const char* WidthName(SIMD_Width w) {
    static const char* names[] = {
        "64-bit (MMX)", "128-bit (SSE)", "256-bit (AVX)", "512-bit (AVX-512)", "Mixed"
    };
    return names[w];
}

const char* CategoryName(SIMD_Category c) {
    static const char* names[] = {
        "FP-Arithmetic", "FP-Compare", "FP-Convert", "FP-Move", "FP-Horizontal",
        "INT-Arithmetic", "INT-Compare", "INT-Pack", "INT-Shift", "INT-Logical",
        "Shuffle", "Broadcast", "Gather/Scatter",
        "AES", "CLMUL", "SHA", "Mask", "Move", "Other"
    };
    return names[c];
}

//=============================================================================
// Pin Instrumentation
//=============================================================================

VOID Instruction(INS ins, VOID* v) {
    string mnemonic = INS_Mnemonic(ins);
    
    g_stats.total_instructions++;
    
    SIMD_Family fam = ClassifyFamily(mnemonic);
    
    if (fam == FAM_OTHER) return; // Not SIMD
    
    SIMD_Width wid = ClassifyWidth(fam, mnemonic);
    SIMD_Category cat = ClassifyCategory(fam, mnemonic);
    
    // Update statistics
    g_stats.family[fam]++;
    g_stats.width[wid]++;
    g_stats.category[cat]++;
    g_stats.total_simd++;
    
    if (INS_IsMemoryRead(ins) || INS_IsMemoryWrite(ins)) {
        g_stats.memory_operand_count++;
    }
    
    // Scalar vs Packed
    if (mnemonic.find("SS") != string::npos || mnemonic.find("SD") != string::npos) {
        g_stats.scalar_count++;
    } else {
        g_stats.packed_count++;
    }
    
    // FP vs INT
    if (cat >= CAT_FP_ARITH && cat <= CAT_FP_HORIZONTAL) {
        g_stats.fp_total++;
    } else if (cat >= CAT_INT_ARITH && cat <= CAT_INT_LOGICAL) {
        g_stats.int_total++;
    } else if (cat == CAT_AES || cat == CAT_CLMUL || cat == CAT_SHA) {
        g_stats.crypto_total++;
    }
}

VOID Fini(INT32 code, VOID* v) {
    ofstream outfile("simd_vectorization_pin.out");
    
    double total = (double)g_stats.total_simd;
    if (total == 0) total = 1;
    double total_instr = (double)g_stats.total_instructions;
    if (total_instr == 0) total_instr = 1;
    
    outfile << fixed << setprecision(2);
    outfile << "\n\n";
    outfile << "=============================================================\n";
    outfile << "           SIMD Vectorization Analysis Results\n";
    outfile << "=============================================================\n\n";
    
    // Summary
    outfile << "=== Summary ===" << endl;
    outfile << "Total Instructions:    " << g_stats.total_instructions << endl;
    outfile << "SIMD Instructions:    " << g_stats.total_simd << endl;
    outfile << "SIMD Ratio:           " << (total/total_instr*100) << "%" << endl;
    outfile << "Packed Instructions:  " << g_stats.packed_count << " (" 
            << (g_stats.packed_count/total*100) << "%)" << endl;
    outfile << "Scalar Instructions:  " << g_stats.scalar_count << " ("
            << (g_stats.scalar_count/total*100) << "%)" << endl;
    outfile << "Memory Operands:      " << g_stats.memory_operand_count << " ("
            << (g_stats.memory_operand_count/total*100) << "%)" << endl;
    outfile << endl;
    
    // By Extension Family
    outfile << "=== By Extension Family ===" << endl;
    for (int i = 0; i < FAM_COUNT; i++) {
        if (g_stats.family[i] > 0) {
            outfile << setw(15) << FamilyName((SIMD_Family)i) << ": "
                    << setw(10) << g_stats.family[i] << " ("
                    << setw(6) << (g_stats.family[i]/total*100) << "%)" << endl;
        }
    }
    outfile << endl;
    
    // By Bit Width
    outfile << "=== By Bit Width ===" << endl;
    for (int i = 0; i < WID_COUNT; i++) {
        if (g_stats.width[i] > 0) {
            outfile << setw(20) << WidthName((SIMD_Width)i) << ": "
                    << setw(10) << g_stats.width[i] << " ("
                    << setw(6) << (g_stats.width[i]/total*100) << "%)" << endl;
        }
    }
    outfile << endl;
    
    // By Category
    outfile << "=== By Operation Category ===" << endl;
    for (int i = 0; i < CAT_COUNT; i++) {
        if (g_stats.category[i] > 0) {
            outfile << setw(18) << CategoryName((SIMD_Category)i) << ": "
                    << setw(10) << g_stats.category[i] << " ("
                    << setw(6) << (g_stats.category[i]/total*100) << "%)" << endl;
        }
    }
    outfile << endl;
    
    // Key Ratios
    outfile << "=== Key Ratios ===" << endl;
    outfile << "FP / Total SIMD:    " << (g_stats.fp_total/total*100) << "%" << endl;
    outfile << "INT / Total SIMD:   " << (g_stats.int_total/total*100) << "%" << endl;
    outfile << "Crypto / Total:      " << (g_stats.crypto_total/total*100) << "%" << endl;
    outfile << "FP / INT Ratio:     " << fixed << setprecision(4) 
            << ((g_stats.int_total > 0) ? (double)g_stats.fp_total/g_stats.int_total : 0) << endl;
    outfile << "Packed / Scalar:    " << ((g_stats.scalar_count > 0) ? 
            (double)g_stats.packed_count/g_stats.scalar_count : 0) << endl;
    outfile << endl;
    
    // Detailed Breakdown
    outfile << "=== Detailed Extension Breakdown ===" << endl;
    
    UINT64 sse_total = g_stats.family[FAM_SSE] + g_stats.family[FAM_SSE2] +
                      g_stats.family[FAM_SSE3] + g_stats.family[FAM_SSSE3] +
                      g_stats.family[FAM_SSE41] + g_stats.family[FAM_SSE42];
    UINT64 avx_total = g_stats.family[FAM_AVX] + g_stats.family[FAM_AVX2] + 
                       g_stats.family[FAM_FMA];
    UINT64 avx512_total = g_stats.family[FAM_AVX512F] + g_stats.family[FAM_AVX512CD] +
                         g_stats.family[FAM_AVX512BW] + g_stats.family[FAM_AVX512DQ] +
                         g_stats.family[FAM_AVX512VL];
    
    outfile << "SSE Family (128-bit):  " << sse_total << " (" << (sse_total/total*100) << "%)" << endl;
    outfile << "  - SSE:              " << g_stats.family[FAM_SSE] << endl;
    outfile << "  - SSE2:             " << g_stats.family[FAM_SSE2] << endl;
    outfile << "  - SSE3:             " << g_stats.family[FAM_SSE3] << endl;
    outfile << "  - SSSE3:            " << g_stats.family[FAM_SSSE3] << endl;
    outfile << "  - SSE4.1:           " << g_stats.family[FAM_SSE41] << endl;
    outfile << "  - SSE4.2:           " << g_stats.family[FAM_SSE42] << endl;
    outfile << endl;
    
    outfile << "AVX Family (256-bit): " << avx_total << " (" << (avx_total/total*100) << "%)" << endl;
    outfile << "  - AVX:              " << g_stats.family[FAM_AVX] << endl;
    outfile << "  - AVX2:             " << g_stats.family[FAM_AVX2] << endl;
    outfile << "  - FMA:              " << g_stats.family[FAM_FMA] << endl;
    outfile << endl;
    
    outfile << "AVX-512 Family (512-bit): " << avx512_total << " (" << (avx512_total/total*100) << "%)" << endl;
    outfile << "  - AVX-512F:          " << g_stats.family[FAM_AVX512F] << endl;
    outfile << "  - AVX-512BW:         " << g_stats.family[FAM_AVX512BW] << endl;
    outfile << "  - AVX-512DQ:         " << g_stats.family[FAM_AVX512DQ] << endl;
    outfile << "  - AVX-512VL:         " << g_stats.family[FAM_AVX512VL] << endl;
    outfile << "  - AVX-512CD:         " << g_stats.family[FAM_AVX512CD] << endl;
    outfile << endl;
    
    outfile << "Cryptographic:          " << g_stats.crypto_total << " (" << (g_stats.crypto_total/total*100) << "%)" << endl;
    outfile << "  - AES-NI:            " << g_stats.family[FAM_AES] << endl;
    outfile << "  - PCLMULQDQ:         " << g_stats.family[FAM_CLMUL] << endl;
    outfile << "  - SHA Extensions:    " << g_stats.family[FAM_SHA] << endl;
    outfile << endl;
    
    outfile << "=============================================================\n";
    
    outfile.close();
}

int main(int argc, char* argv[]) {
    PIN_Init(argc, argv);
    
    INS_AddInstrumentFunction(Instruction, 0);
    PIN_AddFiniFunction(Fini, 0);
    
    PIN_StartProgram();
    return 0;
}
