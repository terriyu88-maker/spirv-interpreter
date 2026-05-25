# SPIR-V 解释器 - Windows 版

## 文件说明

- `spirv-interpreter.exe` - Windows 64 位可执行文件（静态链接，无外部依赖）
- `v_kernel.vspv` - V 公司格式测试文件
- `llvm_kernel.spv.llvm` - LLVM 格式测试文件
- `example.spvasm` - SPIRV-Tools 格式测试文件

## 使用方法

### 在 Windows 命令行中运行

```cmd
cd spirv-interpreter-cpp

:: 默认英文输出
spirv-interpreter.exe your_file.spv

:: 中文输出
spirv-interpreter.exe --language zh your_file.spv
spirv-interpreter.exe -l zh kernel.vspv

:: 输出到文件
spirv-interpreter.exe -o output.txt your_file.spv
```

### 支持的格式

| 格式 | 文件后缀 | 示例 | 特征 |
|------|---------|------|------|
| SPIRV-Tools | `.spvasm`, `.spv.asm` | `%1 = OpTypeInt 32 0` | `%id = Op...` 格式 |
| LLVM | `.spv.llvm`, `.spv.dis`, `.llvm.spv` | `1: OpTypeInt 32 0` | `id: Op...` 格式 |
| V 公司 | `.vspv` | `2: OpTypeInt 32 0` | `// ` 注释，`id: Op...` 格式 |

### 命令行选项

```
用法: spirv-interpreter.exe [选项] [文件]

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

### 示例输出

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
      - signed: 0
      - width: 32
  %3 (%3): Unsigned 64-bit integer type
      - signed: 0
      - width: 64

[Constant Definitions]
  %10 (%10) = 42

[Function Definitions]
  %1 (%1): Function
      - Return Type: %5

[Instruction Details]
  Line 5: OpCapability
    Semantics: Declares required capabilities
    Operands:
      [0] Addresses - Identifier: Addresses

  Line 25: %15 (%15) = OpBitcast
    Semantics: Bitwise reinterpretation (type cast)
    Operands:
      [0] %3 - Type reference: %3
      [1] 14 - Integer value

[Module Analysis]
  Shader Type: OpenCL Kernel
  Main Features: Memory write
  Data Types: Integer, Vector

  Description: This is a OpenCL Kernel.
```

## 技术细节

- 编译工具：MinGW-w64 (GCC)
- C++ 标准：C++17
- 编译选项：`-O2 -static`
- 文件大小：约 2.7MB
- 无运行时依赖（已静态链接）
