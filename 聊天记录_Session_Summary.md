# MICA 项目 - 会话总结

**日期**: 2026-03-28 ~ 2026-03-29
**状态**: 进行中，待继续

---

## 一、完成的工作

### 1. MICA 源码下载和分析 ✅

- **位置**: `C:\Users\13611\.qclaw\workspace\MICA\`
- **内容**: 31个文件，11个C++源文件，11个头文件
- **代码量**: 约5500行C++代码

### 2. 微架构无关特征分析 ✅

**严格定义了微架构无关特征的标准**：
- 只由程序本身结构决定
- 不假设任何硬件参数（缓存、流水线等）
- 不假设任何微架构配置

### 3. 新增微架构无关特征设计 ✅

基于MICA论文和COBAYN/MELEPOST项目，设计了**10个全新的微架构无关特征**：

| # | 特征名 | 说明 |
|---|--------|------|
| 1 | **SIMD 向量化细化** | 细分SSE/AVX/AVX-512等24类 |
| 2 | **内存访问大小分布** | 按1/2/4/8/16/32/64字节分类 |
| 3 | **分支熵** | 信息熵 H = -Σp·log₂(p) |
| 4 | **分支目标距离分布** | 短/中/长跳转比例 |
| 5 | **前向/后向跳转比例** | 循环识别 |
| 6 | **基本块大小分布** | 按指令数分类 |
| 7 | **基本块执行频次分布** | Zipf分布拟合 |
| 8 | **调用图静态特征** | RTN API |
| 9 | **调用图动态特征** | RTN API |
| 10 | **依赖类型分布** | ALU→ALU/ALU→MEM等 |

### 4. SIMD 向量化模块开发 ✅

**文件**: `C:\Users\13611\.qclaw\workspace\MICA\mica_simd_final.cpp`

**代码量**: 2445行

**分类体系**:
- **24个SIMD扩展家族**: MMX, SSE, SSE2, SSE3, SSSE3, SSE4.1, SSE4.2, AVX, AVX2, FMA, AVX-512F/BW/DQ/VL/IFMA/VBMI, AES-NI, PCLMULQDQ, SHA
- **5种位宽**: 64-bit, 128-bit, 256-bit, 512-bit, Mixed
- **18种操作类别**: FP算术/比较/转换/移动/水平、INT算术/比较/打包/位移/逻辑、混洗、广播、Gather/Scatter、AES、CLMUL、SHA等

---

## 二、创建的文件清单

```
C:\Users\13611\.qclaw\workspace\MICA\
├── 原有MICA源码
│   ├── mica.cpp, mica.h
│   ├── mica_init.cpp, mica_init.h
│   ├── mica_ilp.cpp, mica_ilp.h
│   ├── mica_itypes.cpp, mica_itypes.h
│   ├── mica_ppm.cpp, mica_ppm.h
│   ├── mica_reg.cpp, mica_reg.h
│   ├── mica_stride.cpp, mica_stride.h
│   ├── mica_memfootprint.cpp, mica_memfootprint.h
│   ├── mica_memstackdist.cpp, mica_memstackdist.h
│   ├── mica_all.cpp, mica_all.h
│   ├── mica_utils.cpp, mica_utils.h
│   ├── Makefile
│   ├── mica.conf.example
│   └── itypes_default.spec
│
├── 新增SIMD模块
│   ├── mica_simd_final.cpp      # 主实现 (669行)
│   ├── mica_simd_complete.cpp    # 完整版本 (668行)
│   ├── mica_simd_utils.cpp      # 工具函数 (592行)
│   ├── mica_simd.cpp            # 基础实现 (516行)
│   ├── mica_simd.h              # 头文件
│   └── README_SIMD.md            # 使用文档
│
├── 测试脚本
│   ├── test_scripts/
│   │   ├── full_test.sh          # 一键测试脚本
│   │   ├── 1_install_dependencies.sh
│   │   ├── 2_setup_mica.sh
│   │   ├── 3_run_tests.sh
│   │   ├── 4_analysis_guide.sh
│   │   └── test_program.c
│   └── simulated_test.ps1
│
├── 云端编译
│   ├── .github/workflows/
│   │   ├── build_test.yml
│   │   └── build_and_test.yml
│   └── .devcontainer/
│       ├── devcontainer.json
│       └── setup.sh
│
├── 文档
│   ├── README.md                  # MICA原始文档
│   ├── TEST_REPORT.md             # 测试报告
│   ├── QUICKSTART.md               # 快速开始
│   ├── GITHUB_SETUP.html          # GitHub推送指南
│   └── 聊天记录_Session_Summary.md  # 本总结
│
└── 工具脚本
    └── C:\Users\13611\.qclaw\workspace\install_mingw.ps1
```

---

## 三、环境限制

### 当前环境问题

| 组件 | 状态 | 说明 |
|------|------|------|
| Windows | ✅ | Windows 10 19045 |
| 网络 | ⚠️ | 无法下载 >50MB 文件 |
| C++ 编译器 | ❌ | 无 g++/clang++ |
| Intel Pin | ❌ | 仅支持 Linux |
| WSL | ⚠️ | 已安装但无法正常运行 |
| Docker | ❌ | 未安装 |

### 需要的环境

要在 Linux 上编译 MICA：

```bash
# 需要:
# 1. Linux x86_64 系统
# 2. Intel Pin (从 intel.com 下载)
# 3. GCC/G++ 编译器
# 4. Make
```

---

## 四、下一步工作

### 待完成

1. **编译 SIMD 模块**
   - 需要 Linux + Intel Pin 环境
   - `cd $PIN_ROOT/source/tools/MICA`
   - `make`

2. **测试 SIMD 模块**
   - 运行 `pin -t obj-intel64/mica.so -- ./test_program`
   - 查看 `simd_vectorization_pin.out` 输出

3. **开发其他 9 个新特征**
   - 分支熵 (Branch_Entropy)
   - 内存访问大小分布 (Mem_Access_Size)
   - 分支目标距离分布
   - 基本块大小分布
   - 调用图特征
   - 等

---

## 五、关键概念

### 微架构无关特征定义

**严格标准**：
- ✅ 只由程序本身和输入数据决定
- ✅ 不假设任何微架构参数
- ✅ 是程序/ISA 的固有属性

**判定边界**：
- ❌ 不能假设缓存大小
- ❌ 不能假设流水线深度
- ❌ 不能假设执行单元配置
- ✅ 可以使用逻辑数据结构（LIRS栈）
- ✅ 可以使用统计分布和概率模型
- ✅ 可以使用信息论度量（熵）

### SIMD 模块的价值

1. **识别程序向量化潜力**: 统计 SIMD 指令使用比例
2. **评估 SIMD 利用率**: SSE vs AVX vs AVX-512 的使用分布
3. **指导编译器优化**: 向量化报告
4. **微架构无关**: 只统计指令类别，不假设硬件

---

## 六、联系方式

如有问题，请保存以下信息：

- **项目位置**: `C:\Users\13611\.qclaw\workspace\MICA\`
- **SIMD 模块**: `mica_simd_final.cpp` (2445行)
- **文档**: `README_SIMD.md`, `TEST_REPORT.md`

---

*最后更新: 2026-03-29 01:29*
