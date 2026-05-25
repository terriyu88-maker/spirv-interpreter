#include "spirv_interpreter.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

void printUsage(const char* program_name) {
    std::cout << "SPIR-V Interpreter - Parses SPIR-V text and outputs semantic explanation\n"
              << "\n"
              << "Usage: " << program_name << " [options] [file]\n"
              << "\n"
              << "Arguments:\n"
              << "  file                 SPIR-V file path, or - to read from stdin\n"
              << "\n"
              << "Options:\n"
              << "  -h, --help           Show help information\n"
              << "  -f, --format FORMAT  Specify input format (auto, llvm, spirv-tools, v)\n"
              << "                       Default: auto (auto-detect by extension or content)\n"
              << "  -l, --language LANG  Specify output language (zh, en)\n"
              << "                       Default: en (English)\n"
              << "  -o, --output FILE    Write output to file instead of stdout\n"
              << "\n"
              << "Supported Formats:\n"
              << "  .spvasm, .spv.asm    SPIRV-Tools format (%id = OpName)\n"
              << "  .spv.llvm, .spv.dis  LLVM/SPIR-V format (id: OpType)\n"
              << "  .vspv                V Company SPIR-V format (id: OpType)\n"
              << "\n"
              << "Examples:\n"
              << "  " << program_name << " shader.spvasm\n"
              << "  " << program_name << " module.spv.llvm\n"
              << "  " << program_name << " --format llvm input.spv\n"
              << "  " << program_name << " --language zh shader.spvasm\n"
              << "  " << program_name << " -o output.txt shader.spvasm\n"
              << "  cat shader.spvasm | " << program_name << " -\n";
}

std::string readFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开文件：" + filepath);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string readStdin() {
    std::stringstream buffer;
    buffer << std::cin.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    std::string filepath;
    std::string format_str = "auto";
    std::string lang_str = "en";
    std::string output_file;
    
    // 解析命令行参数
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-f" || arg == "--format") {
            if (i + 1 < argc) {
                format_str = argv[++i];
            } else {
                std::cerr << "Error: --format requires an argument\n";
                return 1;
            }
        } else if (arg == "-l" || arg == "--language") {
            if (i + 1 < argc) {
                lang_str = argv[++i];
            } else {
                std::cerr << "Error: --language requires an argument\n";
                return 1;
            }
        } else if (arg == "-o" || arg == "--output") {
            if (i + 1 < argc) {
                output_file = argv[++i];
            } else {
                std::cerr << "Error: --output requires an argument\n";
                return 1;
            }
        } else if (arg[0] != '-') {
            filepath = arg;
        } else {
            std::cerr << "Unknown option: " << arg << "\n";
            return 1;
        }
    }
    
    // 检查是否提供了文件
    if (filepath.empty()) {
        printUsage(argv[0]);
        return 1;
    }
    
    try {
        // 读取文件内容
        std::string spirv_text;
        if (filepath == "-") {
            spirv_text = readStdin();
        } else {
            spirv_text = readFile(filepath);
        }
        
        // 创建解释器并解析
        spirv::SPIRVInterpreter interpreter;
        
        // 设置输出语言（在分析之前设置，以便描述使用正确的语言）
        if (lang_str == "zh") {
            interpreter.setLanguage(spirv::Language::Chinese);
        } else {
            interpreter.setLanguage(spirv::Language::English);
        }
        
        interpreter.parse(spirv_text);
        interpreter.analyze();
        
        // 获取解释结果
        std::string result = interpreter.explain();
        
        // 输出到文件或标准输出
        if (!output_file.empty()) {
            std::ofstream out(output_file);
            if (!out.is_open()) {
                std::cerr << "Error: Cannot open output file: " << output_file << std::endl;
                return 1;
            }
            out << result << std::endl;
            out.close();
        } else {
            std::cout << result << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
