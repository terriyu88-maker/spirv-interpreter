@echo off
REM SPIR-V 解释器 Windows 编译脚本
REM 支持 Visual Studio 和 MinGW

setlocal enabledelayedexpansion

echo ============================================
echo SPIR-V 解释器 C++ 版本 - Windows 编译脚本
echo ============================================
echo.

REM 检查编译器
set COMPILER=
set BUILD_CMD=

REM 检查 Visual Studio
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_PATH="C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    set COMPILER=msvc
    echo 检测到：Visual Studio 2022
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_PATH="C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"
    set COMPILER=msvc
    echo 检测到：Visual Studio 2019
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_PATH="C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Auxiliary\Build\vcvars64.bat"
    set COMPILER=msvc
    echo 检测到：Visual Studio 2019 Professional
)

REM 检查 MinGW
where g++ >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    if "%COMPILER%"=="" (
        set COMPILER=mingw
        echo 检测到：MinGW-w64
    )
)

if "%COMPILER%"=="" (
    echo.
    echo 错误：未检测到可用的 C++ 编译器
    echo.
    echo 请安装以下其中之一:
    echo   1. Visual Studio 2019/2022 (带 C++ 工作负载)
    echo      https://visualstudio.microsoft.com/
    echo   2. MinGW-w64
    echo      https://www.mingw-w64.org/
    echo.
    pause
    exit /b 1
)

echo.
echo 使用编译器：%COMPILER%
echo.

REM 创建构建目录
if not exist "build" mkdir build
cd build

if "%COMPILER%"=="msvc" (
    echo 使用 Visual Studio 编译...
    echo.
    
    REM 初始化 VS 环境
    call %VS_PATH%
    
    REM 使用 Ninja (如果可用) 或 MSBuild
    where ninja >nul 2>nul
    if %ERRORLEVEL% EQU 0 (
        echo 使用 Ninja 构建系统...
        cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release
        ninja
    ) else (
        echo 使用 MSBuild...
        cmake .. -G "Visual Studio 16 2019" -A x64
        cmake --build . --config Release
    )
    
) else if "%COMPILER%"=="mingw" (
    echo 使用 MinGW 编译...
    echo.
    
    cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
    mingw32-make
)

echo.
if %ERRORLEVEL% EQU 0 (
    echo ============================================
    echo 编译成功!
    echo ============================================
    echo.
    echo 可执行文件位置：build\Release\spirv-interpreter.exe
    echo.
    echo 测试运行:
    echo   build\Release\spirv-interpreter.exe ..\..\spirv-interpreter\example.spvasm
    echo.
) else (
    echo ============================================
    echo 编译失败!
    echo ============================================
    echo.
)

cd ..
pause
