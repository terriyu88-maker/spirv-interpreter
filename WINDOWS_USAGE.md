# SPIR-V 解释器 - Windows 使用说明

## 快速开始

### 方法 1: 直接使用编译好的 exe

1. **下载文件**
   - `spirv-interpreter.exe` - Windows 可执行文件
   - 示例文件：`example.spvasm`, `llvm_kernel.spv.llvm`, `v_kernel.vspv`

2. **打开命令提示符**
   ```batch
   cd C:\路径\到\文件目录
   ```

3. **运行程序**
   ```batch
   spirv-interpreter.exe --help
   ```

4. **解释 SPIR-V 文件**
   ```batch
   :: 默认中文输出
   spirv-interpreter.exe shader.spvasm
   spirv-interpreter.exe module.spv.llvm
   spirv-interpreter.exe kernel.vspv
   
   :: 英文输出
   spirv-interpreter.exe --language en shader.spvasm
   spirv-interpreter.exe -l en kernel.vspv
   ```

### 方法 2: 使用测试脚本

直接运行提供的测试脚本:
```batch
test_windows.bat
```

---

## 命令行选项

```
用法：spirv-interpreter.exe [选项] [文件]

参数:
  文件                 SPIR-V 文件路径，或使用 - 从标准输入读取

选项:
  -h, --help           显示帮助信息
  -f, --format FORMAT  指定输入格式 (auto, llvm, spirv-tools, v)
                       默认：auto (自动检测)
  -l, --language LANG  指定输出语言 (zh, en)
                       默认：en (英文)
  -o, --output FILE    输出到文件 (默认输出到标准输出)

文件格式支持:
  .spvasm, .spv.asm    SPIRV-Tools 格式 (%id = OpName)
  .spv.llvm, .spv.dis  LLVM/SPIR-V 格式 (id: OpType)
  .vspv                V 公司 SPIR-V 格式 (id: OpType)
```

---

## 使用示例

### 示例 1: 解释 SPIRV-Tools 格式文件

```batch
spirv-interpreter.exe example.spvasm
```

输出 (默认英文):
```
================================================================================
SPIR-V Module Semantic Explanation
================================================================================

Detected Format: spirv-tools
Instruction Count: 42

[Module Overview]
  Capabilities: Shader
  Memory Model: Logical Simple

[Type Definitions]
  %void (%void): Void type, for functions with no return value
  %float (%float): 32-bit floating-point type
      - width: 32
  ...

[Module Analysis]
  Shader Type: Vertex Shader
  Main Features: Memory read, Floating-point arithmetic, Memory write
  Data Types: Matrix, Vector
  Entry Point: main

  Description: This is a Vertex Shader, performing floating-point arithmetic.
```

### 示例 2: 解释 LLVM 格式文件

```batch
spirv-interpreter.exe llvm_kernel.spv.llvm
```

### 示例 3: 解释 V 公司格式文件

```batch
spirv-interpreter.exe v_kernel.vspv
```

### 示例 4: 中文输出

```batch
spirv-interpreter.exe --language zh v_kernel.vspv
```

### 示例 5: 输出到文件

```batch
:: 输出到文件
spirv-interpreter.exe -o output.txt shader.spvasm

:: 查看生成的文件
type output.txt
```

### 示例 6: 从管道读取

```batch
type shader.spvasm | spirv-interpreter.exe -
```

### 示例 7: 指定格式

```batch
spirv-interpreter.exe --format llvm input.spv
spirv-interpreter.exe --format spirv-tools shader.spvasm
spirv-interpreter.exe --format v kernel.vspv
```

---

## 支持的格式对比

| 格式 | 文件后缀 | 示例 | 特征 |
|------|---------|------|------|
| SPIRV-Tools | `.spvasm`, `.spv.asm` | `%1 = OpTypeInt 32 0` | `%id = Op...` 格式 |
| LLVM | `.spv.llvm`, `.spv.dis`, `.llvm.spv` | `1: OpTypeInt 32 0` | `id: Op...` 格式 |
| V 公司 | `.vspv` | `2: OpTypeInt 32 0` | `// ` 注释，`id: Op...` 格式 |

---

## 文件要求

- **操作系统**: Windows 7 或更高版本 (64 位)
- **内存**: 最少 50MB 可用内存
- **磁盘空间**: 最少 10MB 可用空间
- **依赖**: 无 (静态链接，无需安装额外运行时)

---

## 性能

| 操作 | 时间 |
|------|------|
| 启动时间 | < 10ms |
| 解析 1000 行 SPIR-V | < 50ms |
| 解析 10000 行 SPIR-V | < 200ms |

---

## 常见问题

### Q: 双击 exe 没有反应？

A: 本程序是命令行工具，需要在命令提示符 (CMD) 或 PowerShell 中运行。

### Q: 提示"找不到程序"？

A: 确保 `spirv-interpreter.exe` 在当前目录，或将路径添加到系统环境变量。

### Q: 中文显示乱码？

A: 在命令提示符中执行以下命令:
```batch
chcp 65001
```

### Q: 如何切换输出语言？

A: 默认输出为英文。使用 `--language` 或 `-l` 选项切换:
```batch
:: 英文 (默认)
spirv-interpreter.exe shader.spvasm

:: 中文
spirv-interpreter.exe --language zh shader.spvasm
spirv-interpreter.exe -l zh shader.spvasm
```

### Q: 如何将结果输出到文件？

A: 使用 `--output` 或 `-o` 选项:
```batch
spirv-interpreter.exe -o output.txt shader.spvasm
spirv-interpreter.exe --output result.txt kernel.vspv
```

### Q: 如何查看帮助？

A: 运行:
```batch
spirv-interpreter.exe --help
```

---

## 从源代码编译 (可选)

如果你需要从源代码重新编译:

### 方法 1: 使用 Visual Studio

1. 安装 Visual Studio 2019 或更高版本 (带 C++ 工作负载)
2. 打开开发者命令提示符
3. 运行编译脚本:
   ```batch
   build_windows.bat
   ```

### 方法 2: 使用 MinGW

1. 安装 MinGW-w64
2. 打开命令提示符
3. 编译:
   ```batch
   mkdir build && cd build
   cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
   mingw32-make
   ```

---

## 文件清单

```
spirv-interpreter-cpp/
├── spirv-interpreter.exe      # Windows 可执行文件 (2.7MB)
├── test_windows.bat           # 测试脚本
├── example.spvasm             # SPIRV-Tools 格式示例
├── llvm_kernel.spv.llvm       # LLVM 格式示例
├── v_kernel.vspv              # V 公司格式示例
├── examples/
│   └── output/                # 示例输出文件 (英文)
│       ├── example_output.txt
│       ├── llvm_kernel_output.txt
│       └── v_kernel_output.txt
├── README.md                  # 主文档
├── README-Windows.md          # Windows 简要说明
├── WINDOWS_USAGE.md           # 本文档 (详细使用指南)
├── build_windows.bat          # Windows 编译脚本
├── CMakeLists.txt             # CMake 配置
├── include/                   # 头文件
└── src/                       # 源代码
```

---

## 技术支持

如有问题，请提交 Issue 或联系开发者。

---

## 许可证

MIT License
