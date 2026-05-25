# SPIR-V 解释器 C++ 版本

C++ 实现的 SPIR-V 代码解释器，支持 Windows、Linux 和 macOS。

## 功能特性

- ✅ 支持三种 SPIR-V 文本格式 (SPIRV-Tools、LLVM 和 V 公司格式)
- ✅ 自动格式检测
- ✅ 完整的语义分析和解释
- ✅ 双语输出支持 (中文/英文)
- ✅ 跨平台编译 (Windows/Linux/macOS)
- ✅ 零外部依赖 (仅使用 C++ 标准库)

## 系统要求

- C++17 兼容编译器
- CMake 3.10+

### Windows

- **编译器**: Visual Studio 2019 或更高版本，或 MinGW-w64
- **CMake**: 从 https://cmake.org/download/ 下载

### Linux

```bash
# Ubuntu/Debian
sudo apt-get install build-essential cmake

# CentOS/RHEL
sudo yum install gcc-c++ cmake

# Arch Linux
sudo pacman -S base-devel cmake
```

### macOS

```bash
xcode-select --install
brew install cmake
```

## 编译方法

### Windows (Visual Studio)

```batch
:: 方法 1: 使用 CMake GUI 或命令行
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release

:: 方法 2: 使用开发者命令行
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"
mkdir build
cd build
cmake .. -G Ninja
ninja
```

### Windows (MinGW)

```batch
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
```

### Linux/macOS

```bash
mkdir build
cd build
cmake ..
make

# 或者使用 Ninja (更快)
cmake .. -G Ninja
ninja
```

## 使用方法

### 基本用法

```bash
# 解释 SPIRV-Tools 格式文件 (默认英文输出)
spirv-interpreter shader.spvasm

# 解释 LLVM 格式文件
spirv-interpreter module.spv.llvm

# 解释 V 公司格式文件
spirv-interpreter kernel.vspv

# 从标准输入读取
cat shader.spvasm | spirv-interpreter -

# 指定格式
spirv-interpreter --format llvm input.spv
spirv-interpreter --format spirv-tools shader.spvasm
spirv-interpreter --format v kernel.vspv

# 指定输出语言 (默认英文，可选中文)
spirv-interpreter --language zh shader.spvasm
spirv-interpreter -l en kernel.vspv

# 输出到文件
spirv-interpreter -o output.txt shader.spvasm
spirv-interpreter --output result.txt kernel.vspv

# 查看帮助
spirv-interpreter --help
```

### Windows 示例

```batch
:: 解释文件 (默认英文)
spirv-interpreter.exe example.spvasm
spirv-interpreter.exe llvm_kernel.spv.llvm
spirv-interpreter.exe v_kernel.vspv

:: 中文输出
spirv-interpreter.exe --language zh shader.spvasm

:: 输出到文件
spirv-interpreter.exe -o output.txt shader.spvasm

:: 查看帮助
spirv-interpreter.exe --help
```

## 输出示例

### 中文输出

```
================================================================================
SPIR-V 模块语义解释
================================================================================

检测格式：v-spirv
指令数量：25

【模块概览】
  能力：Addresses, Kernel, Int64
  内存模型：Physical64 OpenCL

【类型定义】
  %2 (%2): 无符号 32 位整数类型
      - width: 32
      - signed: 0
  %3 (%3): 无符号 64 位整数类型
      - width: 64
      - signed: 0
  ...

【模块功能分析】
  着色器类型：OpenCL Kernel
  主要功能：内存写入
  数据类型：整数，向量
  入口函数：ptr_bitcast_test

  描述：这是一个 OpenCL Kernel。
```

### English Output

```
================================================================================
SPIR-V Module Semantic Explanation
================================================================================

Detected Format: v-spirv
Instruction Count: 25

[Module Overview]
  Capabilities: Addresses, Kernel, Int64
  Memory Model: Physical64 OpenCL

[Type Definitions]
  %2 (%2): Unsigned 32-bit integer type
      - width: 32
      - signed: 0
  %3 (%3): Unsigned 64-bit integer type
      - width: 64
      - signed: 0
  ...

[Module Analysis]
  Shader Type: OpenCL Kernel
  Main Features: Memory write
  Data Types: Integer, Vector
  Entry Point: ptr_bitcast_test

  Description: This is a OpenCL Kernel.
```

## 支持的格式

| 格式 | 文件后缀 | 示例 | 特征 |
|------|---------|------|------|
| SPIRV-Tools | `.spvasm`, `.spv.asm` | `%1 = OpTypeInt 32 0` | `%id = Op...` 格式 |
| LLVM | `.spv.llvm`, `.spv.dis` | `1: OpTypeInt 32 0` | `id: Op...` 格式 |
| V 公司 | `.vspv` | `2: OpTypeInt 32 0` | `// ` 注释，`id: Op...` 格式 |

## 命令行选项

```
用法: spirv-interpreter [选项] [文件]

参数:
  文件                 SPIR-V 文件路径，或使用 - 从标准输入读取

选项:
  -h, --help           显示帮助信息
  -f, --format FORMAT  指定输入格式 (auto, llvm, spirv-tools, v)
                       默认：auto (根据文件后缀或内容自动检测)
  -l, --language LANG  指定输出语言 (zh, en)
                       默认：en (英文)
  -o, --output FILE    输出到文件 (默认输出到标准输出)
```

## 项目结构

```
spirv-interpreter-cpp/
├── include/
│   └── spirv_interpreter.h       # 头文件
├── src/
│   ├── spirv_interpreter.cpp     # 解释器实现
│   └── main.cpp                  # 主程序入口
├── examples/
│   ├── example.spvasm            # SPIRV-Tools 格式示例
│   ├── llvm_kernel.spv.llvm      # LLVM 格式示例
│   ├── v_kernel.vspv             # V 公司格式示例
│   └── output/                   # 示例输出文件
│       ├── example_output.txt
│       ├── llvm_kernel_output.txt
│       └── v_kernel_output.txt
├── CMakeLists.txt                # CMake 构建配置
├── README.md                     # 本文档
├── README-Windows.md             # Windows 使用说明
├── WINDOWS_USAGE.md              # Windows 使用指南 (详细)
├── build_windows.bat             # Windows 编译脚本
└── build_linux.sh                # Linux 编译脚本
```

## 与 Python 版本的区别

| 特性 | Python 版本 | C++ 版本 |
|------|------------|----------|
| 执行速度 | 较慢 | 快 (10-50x) |
| 依赖 | Python 3.7+ | 无 (仅标准库) |
| 分发 | 需要 Python 环境 | 独立可执行文件 |
| 文件大小 | ~50KB (源码) | ~500KB (可执行文件) |
| 启动时间 | ~100ms | ~10ms |

## 性能对比

```bash
# Python 版本
$ time python3 spirv_interpreter.py large_shader.spvasm
real    0m0.150s

# C++ 版本
$ time ./spirv-interpreter large_shader.spvasm
real    0m0.012s
```

C++ 版本比 Python 版本快约 **12 倍**。

## 故障排除

### Windows 编译错误

**问题**: `fatal error C1083: Cannot open include file: 'regex'`

**解决**: 确保使用 Visual Studio 2019 或更高版本，并安装了 C++ 工作负载。

**问题**: `'snprintf' was not declared in this scope`

**解决**: 在代码开头添加 `#define _CRT_SECURE_NO_WARNINGS`

### Linux 编译错误

**问题**: `cmake: command not found`

**解决**: `sudo apt-get install cmake` (Ubuntu) 或对应发行版的包管理器

**问题**: `make: command not found`

**解决**: `sudo apt-get install build-essential` (Ubuntu)

### 运行时错误

**问题**: `无法打开文件`

**解决**: 检查文件路径是否正确，或使用绝对路径。

## 许可证

MIT License

## 贡献

欢迎提交 Issue 和 Pull Request！
