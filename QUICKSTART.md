# MICA 快速开始指南

## 🚀 方法一：一键脚本（推荐）

在 Linux 机器上运行：

```bash
# 1. 克隆或复制 MICA 目录
git clone https://github.com/boegel/MICA.git
cd MICA

# 2. 运行一键测试脚本
bash test_scripts/full_test.sh
```

这会自动：
- 安装必要的编译工具
- 下载 Intel Pin
- 编译 MICA
- 运行测试程序
- 生成分析结果

---

## 📋 方法二：手动分步操作

### 第一步：安装依赖

```bash
sudo apt-get update
sudo apt-get install -y build-essential g++ gcc make wget curl
```

### 第二步：下载 Intel Pin

1. 访问：https://software.intel.com/content/www/us/en/develop/articles/pin-a-binary-instrumentation-tool-downloads
2. 注册并下载 Linux 版本
3. 解压到 `/opt/`：

```bash
tar -xzf pin-*.tar.gz -C /opt/
sudo ln -sf /opt/pin-* /opt/pin
```

### 第三步：编译 MICA

```bash
# 复制 MICA 到 Pin 工具目录
sudo cp -r MICA /opt/pin/source/tools/

# 编译
cd /opt/pin/source/tools/MICA
sudo make
```

### 第四步：创建测试程序

```bash
cat > test_program.c << 'EOF'
#include <stdio.h>
#include <stdlib.h>

long long fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    printf("fib(20) = %lld\n", fibonacci(20));
    return 0;
}
EOF
gcc -O2 -o test_program test_program.c
```

### 第五步：运行 MICA

```bash
# 创建配置文件
cat > mica.conf << 'EOF'
analysis_type: all
interval_size: full
block_size: 6
page_size: 12
itypes_spec_file: itypes_default.spec
append_pid: yes
EOF

# 运行 MICA
/opt/pin/pin -t obj-intel64/mica.so -- ./test_program

# 查看结果
ls -lh *_pin.out
cat *_pin.out
```

---

## ☁️ 方法三：GitHub Codespaces（无需安装任何东西）

1. 将 MICA 目录推送到你的 GitHub 仓库
2. 点击 "Code" → "Create codespace on main"
3. 在云端 Linux 环境中自动配置
4. 运行 `bash test_scripts/full_test.sh`

---

## 📊 MICA 分析类型

| 分析类型 | 说明 | 命令 |
|---------|------|------|
| `all` | 全部分析 | `analysis_type: all` |
| `ilp` | 指令级并行度 | `analysis_type: ilp` |
| `itypes` | 指令类型分布 | `analysis_type: itypes` |
| `ppm` | 分支预测 | `analysis_type: ppm` |
| `reg` | 寄存器分析 | `analysis_type: reg` |
| `stride` | 数据步长 | `analysis_type: stride` |
| `memfootprint` | 内存占用 | `analysis_type: memfootprint` |
| `memstackdist` | 内存重用距离 | `analysis_type: memstackdist` |

---

## 📁 输出文件

运行后会生成：

```
ilp_full_<pid>_pin.out        # ILP 分析结果
itypes_full_<pid>_pin.out     # 指令类型分布
ppm_full_<pid>_pin.out         # 分支预测结果
reg_full_<pid>_pin.out        # 寄存器分析
stride_full_<pid>_pin.out     # 数据步长
memfootprint_full_<pid>_pin.out  # 内存占用
memstackdist_full_<pid>_pin.out  # 内存重用距离
mica.log                      # 日志文件
```

---

## 🔧 常见问题

### Q: 编译失败 "pin.H not found"
A: 确保 MICA 在 Pin 的 `source/tools/` 目录下

### Q: "Permission denied"
A: 使用 `sudo make` 或确保目录权限正确

### Q: Intel Pin 下载失败
A: 需要从 Intel 官网手动下载（需要注册）

### Q: 可以在 Windows 上运行吗？
A: 不可以，MICA 依赖 Intel Pin，仅支持 Linux

---

## 📚 更多资源

- **MICA GitHub**: https://github.com/boegel/MICA
- **Intel Pin**: https://software.intel.com/content/www/us/en/develop/articles/pin-a-binary-instrumentation-tool.html
- **原始论文**: Hoste & Eeckhout, "MICA: Microarchitecture-Independent Workload Characterization"
