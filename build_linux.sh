#!/bin/bash
# SPIR-V 解释器 Linux/macOS 编译脚本

set -e

echo "============================================"
echo "SPIR-V 解释器 C++ 版本 - Linux/macOS 编译脚本"
echo "============================================"
echo

# 检查编译器
if command -v g++ &> /dev/null; then
    CXX=g++
    echo "检测到：g++ ($(g++ --version | head -1))"
elif command -v clang++ &> /dev/null; then
    CXX=clang++
    echo "检测到：clang++ ($(clang++ --version | head -1))"
else
    echo "错误：未找到 C++ 编译器"
    echo "请安装 g++ 或 clang++:"
    echo "  Ubuntu/Debian: sudo apt-get install build-essential"
    echo "  CentOS/RHEL:   sudo yum install gcc-c++"
    echo "  macOS:         xcode-select --install"
    exit 1
fi

# 检查 CMake
if ! command -v cmake &> /dev/null; then
    echo "错误：未找到 CMake"
    echo "请安装 CMake:"
    echo "  Ubuntu/Debian: sudo apt-get install cmake"
    echo "  CentOS/RHEL:   sudo yum install cmake"
    echo "  macOS:         brew install cmake"
    exit 1
fi

echo "使用 CMake: $(cmake --version | head -1)"
echo

# 创建构建目录
mkdir -p build
cd build

# 检测是否可以使用 Ninja
if command -v ninja &> /dev/null; then
    echo "使用 Ninja 构建系统 (更快)..."
    cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=$CXX
    ninja
else
    echo "使用 Make 构建系统..."
    cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=$CXX
    make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
fi

echo
echo "============================================"
echo "编译成功!"
echo "============================================"
echo
echo "可执行文件位置：build/spirv-interpreter"
echo
echo "测试运行:"
echo "  ./build/spirv-interpreter ../spirv-interpreter/example.spvasm"
echo

# 可选：安装到系统
if [ "$1" == "--install" ]; then
    echo "安装到系统..."
    sudo make install
    echo "已安装到 /usr/local/bin/spirv-interpreter"
fi
