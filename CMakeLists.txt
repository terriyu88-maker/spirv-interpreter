cmake_minimum_required(VERSION 3.10)
project(spirv-interpreter VERSION 1.0.0 LANGUAGES CXX)

# C++17 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 编译选项
if(MSVC)
    # Windows MSVC 编译器选项
    add_compile_options(/W4 /O2)
    add_definitions(/D_CRT_SECURE_NO_WARNINGS)
else()
    # Linux/macOS 编译器选项
    add_compile_options(-Wall -Wextra -O2)
endif()

# 包含目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 源文件
set(SOURCES
    src/spirv_interpreter.cpp
    src/main.cpp
)

# 创建可执行文件
add_executable(spirv-interpreter ${SOURCES})

# 安装规则
install(TARGETS spirv-interpreter DESTINATION bin)

# 复制示例文件到构建目录
file(COPY ${CMAKE_SOURCE_DIR}/../spirv-interpreter/example.spvasm 
     DESTINATION ${CMAKE_BINARY_DIR})
file(COPY ${CMAKE_SOURCE_DIR}/../spirv-interpreter/llvm_kernel.spv.llvm 
     DESTINATION ${CMAKE_BINARY_DIR})
