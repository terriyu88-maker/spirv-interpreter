@echo off
chcp 65001 >nul
echo ============================================
echo SPIR-V 解释器 Windows 版本 - 测试脚本
echo ============================================
echo.

if not exist "spirv-interpreter.exe" (
    echo 错误：找不到 spirv-interpreter.exe
    echo 请先编译或从 release 下载
    pause
    exit /b 1
)

echo 测试 1: SPIRV-Tools 格式 (example.spvasm)
echo --------------------------------------------
spirv-interpreter.exe example.spvasm
echo.
echo.

echo 测试 2: LLVM 格式 (llvm_kernel.spv.llvm)
echo --------------------------------------------
spirv-interpreter.exe llvm_kernel.spv.llvm
echo.
echo.

echo ============================================
echo 测试完成!
echo ============================================
echo.
echo 使用方法:
echo   spirv-interpreter.exe ^<文件路径^>
echo   spirv-interpreter.exe --help
echo.
pause
