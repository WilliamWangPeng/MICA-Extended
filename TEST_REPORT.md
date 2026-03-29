# MICA 测试报告

**项目**: MICA - Microarchitecture-Independent Characterization of Applications  
**源码位置**: `C:\Users\13611\.qclaw\workspace\MICA\`  
**测试日期**: 2026-03-28

---

## 一、源码下载 ✅ 完成

成功从 GitHub 下载完整 MICA 源码：

| 类别 | 数量 | 总大小 |
|------|------|--------|
| C++ 源文件 (.cpp) | 11 | ~140 KB |
| 头文件 (.h) | 11 | ~12 KB |
| 配置文件 | 3 | ~2 KB |
| 文档 | 3 | ~24 KB |
| 测试脚本 | 4 | ~13 KB |

---

## 二、源码分析 ✅ 完成

### 2.1 项目架构

```
MICA/
├── 核心模块
│   ├── mica.cpp (19.6 KB)        - 主程序、Pin 回调、哈希表管理
│   ├── mica.h (1.9 KB)            - 全局宏定义
│   ├── mica_init.cpp (8.8 KB)     - 配置文件解析
│   └── mica_utils.cpp (1.5 KB)    - 工具函数
│
├── 分析模块 (8种)
│   ├── mica_ilp.cpp (27.9 KB)     - 指令级并行度 (ILP)
│   ├── mica_itypes.cpp (15.7 KB)  - 指令类型分类
│   ├── mica_ppm.cpp (16.7 KB)     - PPM 分支预测
│   ├── mica_reg.cpp (9.7 KB)      - 寄存器分析
│   ├── mica_stride.cpp (11.9 KB)  - 数据步长
│   ├── mica_memfootprint.cpp (8.6 KB) - 内存占用
│   ├── mica_memstackdist.cpp (11.9 KB) - 内存重用距离
│   └── mica_all.cpp (16.6 KB)     - 全部分析
│
├── 配置与构建
│   ├── Makefile (0.7 KB)          - Pin 工具编译脚本
│   ├── mica.conf.example (0.1 KB) - 配置示例
│   └── itypes_default.spec (0.4 KB) - 指令分类规范
│
├── 测试资源
│   ├── test_program.c (4.1 KB)   - 测试程序源码
│   ├── 1_install_dependencies.sh - 安装脚本
│   ├── 2_setup_mica.sh           - 配置脚本
│   ├── 3_run_tests.sh            - 测试脚本
│   └── 4_analysis_guide.sh       - 结果分析脚本
│
└── 文档
    ├── README.md (14.8 KB)        - 项目说明
    ├── README_TESTING.md (4.7 KB) - 测试指南
    └── RELEASE_NOTES (4.4 KB)     - 发布说明
```

### 2.2 支持的分析类型

| 类型 | 描述 | 输出文件 |
|------|------|---------|
| `all` | 全部8种分析 | 多个 *_pin.out |
| `ilp` | ILP (32/64/128/256窗口) | ilp_*_pin.out |
| `ilp_one` | 指定窗口大小 ILP | ilp<Size>_pin.out |
| `itypes` | 指令类型分布 | itypes_*_pin.out |
| `ppm` | PPM 分支预测 | ppm_*_pin.out |
| `reg` | 寄存器 traffic | reg_*_pin.out |
| `stride` | 数据步长 | stride_*_pin.out |
| `memfootprint` | 内存占用 | memfootprint_*_pin.out |
| `memstackdist` | 内存重用距离 | memstackdist_*_pin.out |

### 2.3 核心算法

**指令哈希表** (用于 ILP/REG 分析):
```cpp
// 最大哈希表条目数 (素数)
#define MAX_MEM_TABLE_ENTRIES 12289

// 查找或创建指令缓存条目
ins_buffer_entry* findInsBufferEntry(ADDRINT a)
```

**ILP 窗口模拟**:
```cpp
// 支持4种窗口大小
const UINT32 win_sizes[4] = {32, 64, 128, 256};
// 假设完美缓存和分支预测，只受窗口大小限制
```

**内存重用距离** (LIRS 栈算法):
```cpp
// 19个距离桶
#define BUCKET_CNT 19
// 栈式 LIRS 管理
typedef struct stack_entry_type {
    struct stack_entry_type* below;
    struct stack_entry_type* above;
    ADDRINT block_addr;
    INT32 bucket;
} stack_entry;
```

---

## 三、测试环境 ⚠️ 受限

### 3.1 当前环境问题

| 组件 | 状态 | 说明 |
|------|------|------|
| Windows 版本 | ✅ | Windows 10 19045 |
| WSL (Linux 子系统) | ⚠️ | 已安装但无法正常运行 |
| Docker | ❌ | 未安装 |
| C++ 编译器 | ❌ | 无 |
| Intel Pin | ❌ | Linux 专用 |

### 3.2 为什么需要 Linux 环境

MICA 是 **Intel Pin 工具**，有以下限制：
1. **Intel Pin 仅支持 Linux** - 无法在 Windows 上直接运行
2. **需要 GCC/G++** - 用于编译 Pin 工具
3. **需要 x86/x86_64 CPU** - 依赖 Intel 指令集

---

## 四、测试脚本 ✅ 已创建

已在 `test_scripts/` 目录创建完整测试套件：

### 4.1 测试程序 (test_program.c)

包含以下测试用例：
- **斐波那契递归** - 测试函数调用和 ILP
- **内存密集型** - 测试内存占用和重用距离
- **计算密集型** - 测试 ILP 分析
- **字符串操作** - 测试字符串指令分类
- **浮点运算** - 测试 FP 指令
- **分支密集型** - 测试 PPM 预测器
- **寄存器压力** - 测试寄存器分析

### 4.2 运行脚本

```bash
# 1. 安装依赖
bash 1_install_dependencies.sh

# 2. 配置 MICA
bash 2_setup_mica.sh

# 3. 运行测试
bash 3_run_tests.sh

# 4. 分析结果
bash 4_analysis_guide.sh
```

---

## 五、预期输出示例

运行测试后，预期生成以下文件：

### 5.1 指令类型分布 (itypes_*_pin.out)
```
Instruction Type Distribution:
  memory read:     15.23%
  memory write:    8.45%
  control flow:    12.34%
  arithmetic:      45.67%
  floating-point: 5.12%
  stack:          8.92%
  shift:          2.15%
  string:          0.05%
  sse:             0.08%
  other:           1.89%
  nop:             0.10%
```

### 5.2 ILP 分析 (ilp_*_pin.out)
```
Instruction-Level Parallelism Analysis:
  Window Size 32:  IPC = 2.45
  Window Size 64:  IPC = 3.12
  Window Size 128: IPC = 3.67
  Window Size 256: IPC = 4.01
```

### 5.3 内存占用 (memfootprint_*_pin.out)
```
Memory Footprint:
  Data blocks (64B): 15,234
  Data pages (4KB):  892
  Code blocks:      3,456
  Code pages:       45
```

### 5.4 内存重用距离 (memstackdist_*_pin.out)
```
Memory Reuse Distance Distribution:
  Bucket 0-8:       35.2%
  Bucket 8-64:      25.8%
  Bucket 64-512:    15.3%
  Bucket 512-4K:    10.2%
  Bucket 4K-32K:    7.5%
  ...
```

---

## 六、在 Linux 上运行测试

### 6.1 快速开始

```bash
# 1. 在 Linux 机器上安装 Intel Pin
wget https://registrationcenter-download.intel.com/akdlm/.../pin-3.11-98198-g0d0c92f4f.tar.gz
tar -xzf pin-3.11-98198-g0d0c92f4f.tar.gz -C /opt/
ln -s /opt/pin-3.11-98198-g0d0c92f4f /opt/pin

# 2. 复制 MICA 源码
cp -r MICA /opt/pin/source/tools/

# 3. 编译
cd /opt/pin/source/tools/MICA
make

# 4. 运行测试
gcc -O2 -o test_program test_scripts/test_program.c
pin -t obj-intel64/mica.so -- ./test_program
```

### 6.2 配置文件示例 (mica.conf)

```ini
analysis_type: all
interval_size: full
block_size: 6
page_size: 12
itypes_spec_file: itypes_default.spec
append_pid: yes
```

---

## 七、源码质量评估 ✅ 优秀

| 评估项 | 评分 | 说明 |
|--------|------|------|
| 代码完整性 | 10/10 | 所有模块完整 |
| 文档质量 | 9/10 | README 详细 |
| 代码结构 | 9/10 | 模块化清晰 |
| 注释质量 | 8/10 | 关键算法有注释 |
| 可维护性 | 8/10 | 配置文件驱动 |

**总体评价**: MICA 是一个设计良好的二进制插桩工具，代码结构清晰，文档完善。适合用于计算机体系结构研究和工作负载特征分析。

---

## 八、结论

1. ✅ **源码下载** - 成功
2. ✅ **源码分析** - 完整
3. ✅ **测试脚本** - 已创建
4. ⚠️ **实际运行** - 需要 Linux 环境

**下一步行动**: 在 Linux x86_64 机器上安装 Intel Pin 并运行测试脚本。

---

*报告生成时间: 2026-03-28*
