#include "spirv_interpreter.h"
#include <sstream>
#include <algorithm>
#include <regex>
#include <cctype>
#include <set>

namespace spirv {

// 静态常量定义
const std::map<std::string, std::string> SPIRVInterpreter::OPCODE_DESCRIPTIONS = {
    {"OpCapability", "声明模块需要的能力"},
    {"OpExtension", "声明模块需要的扩展"},
    {"OpExtInstImport", "导入扩展指令集"},
    {"OpMemoryModel", "定义内存模型"},
    {"OpSource", "指定源语言信息"},
    {"OpSourceContinued", "源文件内容续行"},
    {"OpSourceExtension", "源语言扩展"},
    {"OpName", "为 ID 指定调试名称"},
    {"OpMemberName", "为结构体成员指定名称"},
    {"OpTypeVoid", "定义空类型"},
    {"OpTypeBool", "定义布尔类型"},
    {"OpTypeInt", "定义整数类型"},
    {"OpTypeFloat", "定义浮点类型"},
    {"OpTypeVector", "定义向量类型"},
    {"OpTypeMatrix", "定义矩阵类型"},
    {"OpTypeImage", "定义图像类型"},
    {"OpTypeSampler", "定义采样器类型"},
    {"OpTypeSampledImage", "定义采样图像类型"},
    {"OpTypeArray", "定义数组类型"},
    {"OpTypeRuntimeArray", "定义运行时数组类型"},
    {"OpTypeStruct", "定义结构体类型"},
    {"OpTypeOpaque", "定义不透明类型"},
    {"OpTypePointer", "定义指针类型"},
    {"OpTypeFunction", "定义函数类型"},
    {"OpTypeEvent", "定义事件类型"},
    {"OpTypeDeviceEvent", "定义设备事件类型"},
    {"OpTypeReserveId", "定义保留 ID 类型"},
    {"OpTypeQueue", "定义队列类型"},
    {"OpTypePipe", "定义管道类型"},
    {"OpTypeForwardPointer", "前向指针声明"},
    {"OpConstantTrue", "定义真值常量"},
    {"OpConstantFalse", "定义假值常量"},
    {"OpConstant", "定义常量"},
    {"OpConstantComposite", "定义复合常量"},
    {"OpConstantSampler", "定义常量采样器"},
    {"OpConstantNull", "定义空常量"},
    {"OpSpecConstantTrue", "定义 specialization 真值常量"},
    {"OpSpecConstantFalse", "定义 specialization 假值常量"},
    {"OpSpecConstant", "定义 specialization 常量"},
    {"OpVariable", "声明变量"},
    {"OpVariablePointer", "声明变量指针"},
    {"OpFunction", "函数定义开始"},
    {"OpFunctionParameter", "函数参数声明"},
    {"OpFunctionEnd", "函数定义结束"},
    {"OpFunctionCall", "函数调用"},
    {"OpLabel", "基本块标签"},
    {"OpBranch", "无条件分支"},
    {"OpBranchConditional", "条件分支"},
    {"OpSwitch", "开关跳转"},
    {"OpKill", "终止 fragment shader"},
    {"OpReturn", "从函数返回"},
    {"OpReturnValue", "带返回值返回"},
    {"OpUnreachable", "标记不可达代码"},
    {"OpLoad", "从内存加载"},
    {"OpStore", "存储到内存"},
    {"OpCopyMemory", "内存拷贝"},
    {"OpCopyObject", "对象拷贝"},
    {"OpAccessChain", "计算访问链"},
    {"OpInBoundsAccessChain", "计算边界内访问链"},
    {"OpPtrAccessChain", "计算指针访问链"},
    {"OpArrayLength", "获取数组长度"},
    {"OpIAdd", "整数加法"},
    {"OpISub", "整数减法"},
    {"OpIMul", "整数乘法"},
    {"OpIDiv", "整数除法"},
    {"OpIUMod", "无符号整数取模"},
    {"OpSRem", "有符号余数"},
    {"OpUMod", "无符号取模"},
    {"OpFAdd", "浮点加法"},
    {"OpFSub", "浮点减法"},
    {"OpFMul", "浮点乘法"},
    {"OpFDiv", "浮点除法"},
    {"OpFRem", "浮点余数"},
    {"OpFMod", "浮点取模"},
    {"OpDecorate", "装饰器"},
    {"OpMemberDecorate", "成员装饰器"},
    {"OpDecorationGroup", "装饰器组"},
    {"OpGroupDecorate", "组装饰器"},
    {"OpGroupMemberDecorate", "组成员装饰器"},
    {"OpExecutionMode", "执行模式"},
    {"OpExecutionModeId", "执行模式 ID"},
    {"OpEntryPoint", "入口点声明"},
    {"OpSelectionMerge", "选择合并"},
    {"OpLoopMerge", "循环合并"},
    {"OpPhi", "Phi 函数 (SSA)"},
    {"OpNop", "空操作"},
    {"OpUndef", "未定义值"},
    {"OpLine", "源代码行信息"},
    {"OpNoLine", "无行信息"},
    {"OpCompositeExtract", "复合提取"},
    {"OpCompositeInsert", "复合插入"},
    {"OpCompositeConstruct", "复合构造"},
    {"OpConvertFToU", "浮点转无符号整数"},
    {"OpConvertFToS", "浮点转有符号整数"},
    {"OpConvertSToF", "有符号整数转浮点"},
    {"OpConvertUToF", "无符号整数转浮点"},
    {"OpVectorShuffle", "向量混洗"},
    {"OpShiftLeftLogical", "逻辑左移"},
    {"OpShiftRightArithmetic", "算术右移"},
    {"OpInBoundsPtrAccessChain", "计算边界内指针访问链"},
    {"OpBitcast", "位模式重新解释（类型转换）"},
};

const std::map<std::string, std::string> SPIRVInterpreter::STORAGE_CLASS_DESCRIPTIONS = {
    {"UniformConstant", "统一常量 (如图像、采样器)"},
    {"Uniform", "统一内存 (GPU 只读)"},
    {"Output", "输出内存 (着色器输出)"},
    {"Input", "输入内存 (着色器输入)"},
    {"VertexOutput", "顶点输出"},
    {"FragmentInput", "片段输入"},
    {"Private", "私有变量 (每个 invocation)"},
    {"Function", "函数局部变量"},
    {"Generic", "通用内存"},
    {"PushConstant", "推送常量"},
    {"AtomicCounter", "原子计数器"},
    {"Image", "图像存储"},
    {"StorageBuffer", "存储缓冲区"},
    {"CrossWorkgroup", "工作组间共享"},
    {"Workgroup", "工作组内共享"},
};

const std::map<std::string, std::string> SPIRVInterpreter::EXECUTION_MODEL_DESCRIPTIONS = {
    {"Vertex", "顶点着色器"},
    {"TessellationControl", "细分控制着色器"},
    {"TessellationEvaluation", "细分评估着色器"},
    {"Geometry", "几何着色器"},
    {"Fragment", "片段着色器"},
    {"GLCompute", "计算着色器"},
    {"Kernel", "OpenCL Kernel"},
    {"TaskNV", "任务着色器 (NVIDIA)"},
    {"MeshNV", "网格着色器 (NVIDIA)"},
    {"RayGenerationKHR", "光线生成着色器"},
    {"IntersectionKHR", "光线相交着色器"},
    {"AnyHitKHR", "任意命中着色器"},
    {"ClosestHitKHR", "最近命中着色器"},
    {"MissKHR", "光线未命中着色器"},
    {"CallableKHR", "可调用着色器"},
};

// English descriptions
const std::map<std::string, std::string> SPIRVInterpreter::OPCODE_DESCRIPTIONS_EN = {
    {"OpCapability", "Declares required capabilities"},
    {"OpExtension", "Declares required extensions"},
    {"OpExtInstImport", "Imports extended instruction set"},
    {"OpMemoryModel", "Defines memory model"},
    {"OpSource", "Specifies source language"},
    {"OpSourceContinued", "Source file content continuation"},
    {"OpSourceExtension", "Source language extension"},
    {"OpName", "Assigns debug name to an ID"},
    {"OpMemberName", "Assigns name to struct member"},
    {"OpTypeVoid", "Defines void type"},
    {"OpTypeBool", "Defines boolean type"},
    {"OpTypeInt", "Defines integer type"},
    {"OpTypeFloat", "Defines floating-point type"},
    {"OpTypeVector", "Defines vector type"},
    {"OpTypeMatrix", "Defines matrix type"},
    {"OpTypeImage", "Defines image type"},
    {"OpTypeSampler", "Defines sampler type"},
    {"OpTypeSampledImage", "Defines sampled image type"},
    {"OpTypeArray", "Defines array type"},
    {"OpTypeRuntimeArray", "Defines runtime array type"},
    {"OpTypeStruct", "Defines struct type"},
    {"OpTypeOpaque", "Defines opaque type"},
    {"OpTypePointer", "Defines pointer type"},
    {"OpTypeFunction", "Defines function type"},
    {"OpTypeEvent", "Defines event type"},
    {"OpTypeDeviceEvent", "Defines device event type"},
    {"OpTypeReserveId", "Defines reserve ID type"},
    {"OpTypeQueue", "Defines queue type"},
    {"OpTypePipe", "Defines pipe type"},
    {"OpTypeForwardPointer", "Forward pointer declaration"},
    {"OpConstantTrue", "Defines true constant"},
    {"OpConstantFalse", "Defines false constant"},
    {"OpConstant", "Defines constant"},
    {"OpConstantComposite", "Defines composite constant"},
    {"OpConstantSampler", "Defines constant sampler"},
    {"OpConstantNull", "Defines null constant"},
    {"OpSpecConstantTrue", "Defines specialization true constant"},
    {"OpSpecConstantFalse", "Defines specialization false constant"},
    {"OpSpecConstant", "Defines specialization constant"},
    {"OpVariable", "Declares variable"},
    {"OpVariablePointer", "Declares variable pointer"},
    {"OpFunction", "Function definition start"},
    {"OpFunctionParameter", "Function parameter declaration"},
    {"OpFunctionEnd", "Function definition end"},
    {"OpFunctionCall", "Function call"},
    {"OpLabel", "Basic block label"},
    {"OpBranch", "Unconditional branch"},
    {"OpBranchConditional", "Conditional branch"},
    {"OpSwitch", "Switch jump"},
    {"OpKill", "Terminates fragment shader"},
    {"OpReturn", "Returns from function"},
    {"OpReturnValue", "Returns with value"},
    {"OpUnreachable", "Marks unreachable code"},
    {"OpLoad", "Loads from memory"},
    {"OpStore", "Stores to memory"},
    {"OpCopyMemory", "Memory copy"},
    {"OpCopyObject", "Object copy"},
    {"OpAccessChain", "Computes access chain"},
    {"OpInBoundsAccessChain", "Computes in-bounds access chain"},
    {"OpPtrAccessChain", "Computes pointer access chain"},
    {"OpArrayLength", "Gets array length"},
    {"OpIAdd", "Integer addition"},
    {"OpISub", "Integer subtraction"},
    {"OpIMul", "Integer multiplication"},
    {"OpIDiv", "Integer division"},
    {"OpIUMod", "Unsigned integer modulo"},
    {"OpSRem", "Signed remainder"},
    {"OpUMod", "Unsigned modulo"},
    {"OpFAdd", "Floating-point addition"},
    {"OpFSub", "Floating-point subtraction"},
    {"OpFMul", "Floating-point multiplication"},
    {"OpFDiv", "Floating-point division"},
    {"OpFRem", "Floating-point remainder"},
    {"OpFMod", "Floating-point modulo"},
    {"OpDecorate", "Decoration"},
    {"OpMemberDecorate", "Member decoration"},
    {"OpDecorationGroup", "Decoration group"},
    {"OpGroupDecorate", "Group decoration"},
    {"OpGroupMemberDecorate", "Group member decoration"},
    {"OpExecutionMode", "Execution mode"},
    {"OpExecutionModeId", "Execution mode ID"},
    {"OpEntryPoint", "Entry point declaration"},
    {"OpSelectionMerge", "Selection merge"},
    {"OpLoopMerge", "Loop merge"},
    {"OpPhi", "Phi function (SSA)"},
    {"OpNop", "No operation"},
    {"OpUndef", "Undefined value"},
    {"OpLine", "Source line info"},
    {"OpNoLine", "No line info"},
    {"OpCompositeExtract", "Composite extract"},
    {"OpCompositeInsert", "Composite insert"},
    {"OpCompositeConstruct", "Composite construct"},
    {"OpConvertFToU", "Float to unsigned int"},
    {"OpConvertFToS", "Float to signed int"},
    {"OpConvertSToF", "Signed int to float"},
    {"OpConvertUToF", "Unsigned int to float"},
    {"OpVectorShuffle", "Vector shuffle"},
    {"OpShiftLeftLogical", "Logical left shift"},
    {"OpShiftRightArithmetic", "Arithmetic right shift"},
    {"OpInBoundsPtrAccessChain", "Computes in-bounds pointer access chain"},
    {"OpBitcast", "Bitwise reinterpretation (type cast)"},
};

const std::map<std::string, std::string> SPIRVInterpreter::STORAGE_CLASS_DESCRIPTIONS_EN = {
    {"UniformConstant", "Uniform constant (e.g., images, samplers)"},
    {"Uniform", "Uniform memory (GPU read-only)"},
    {"Output", "Output memory (shader output)"},
    {"Input", "Input memory (shader input)"},
    {"VertexOutput", "Vertex output"},
    {"FragmentInput", "Fragment input"},
    {"Private", "Private variable (per invocation)"},
    {"Function", "Function-local variable"},
    {"Generic", "Generic memory"},
    {"PushConstant", "Push constant"},
    {"AtomicCounter", "Atomic counter"},
    {"Image", "Image storage"},
    {"StorageBuffer", "Storage buffer"},
    {"CrossWorkgroup", "Cross-workgroup shared"},
    {"Workgroup", "Workgroup-local shared"},
};

const std::map<std::string, std::string> SPIRVInterpreter::EXECUTION_MODEL_DESCRIPTIONS_EN = {
    {"Vertex", "Vertex Shader"},
    {"TessellationControl", "Tessellation Control Shader"},
    {"TessellationEvaluation", "Tessellation Evaluation Shader"},
    {"Geometry", "Geometry Shader"},
    {"Fragment", "Fragment Shader"},
    {"GLCompute", "Compute Shader"},
    {"Kernel", "OpenCL Kernel"},
    {"TaskNV", "Task Shader (NVIDIA)"},
    {"MeshNV", "Mesh Shader (NVIDIA)"},
    {"RayGenerationKHR", "Ray Generation Shader"},
    {"IntersectionKHR", "Ray Intersection Shader"},
    {"AnyHitKHR", "Any Hit Shader"},
    {"ClosestHitKHR", "Closest Hit Shader"},
    {"MissKHR", "Ray Miss Shader"},
    {"CallableKHR", "Callable Shader"},
};

SPIRVInterpreter::SPIRVInterpreter() {}

std::string SPIRVInterpreter::tr(const std::string& zh, const std::string& en) const {
    return (language_ == Language::Chinese) ? zh : en;
}

// 工具函数：去除字符串两端空白
static std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

// 工具函数：字符串转小写
static std::string toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), 
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

// 工具函数：检查是否以某前缀开头
static bool startsWith(const std::string& str, const std::string& prefix) {
    return str.size() >= prefix.size() && 
           str.compare(0, prefix.size(), prefix) == 0;
}

// 工具函数：检查是否是数字
static bool isNumeric(const std::string& str) {
    if (str.empty()) return false;
    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') start = 1;
    if (start >= str.size()) return false;
    
    bool hasDot = false;
    for (size_t i = start; i < str.size(); i++) {
        if (str[i] == '.') {
            if (hasDot) return false;
            hasDot = true;
        } else if (!std::isdigit(static_cast<unsigned char>(str[i]))) {
            return false;
        }
    }
    return true;
}

// 工具函数：检查是否是十六进制
static bool isHex(const std::string& str) {
    if (str.size() < 3) return false;
    if (str[0] != '0' || (str[1] != 'x' && str[1] != 'X')) return false;
    for (size_t i = 2; i < str.size(); i++) {
        char c = str[i];
        if (!std::isxdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

SPIRVFormat detectFormat(const std::string& filepath, const std::string& text) {
    // 根据文件后缀判断
    if (filepath.find(".spv.llvm") != std::string::npos || 
        filepath.find(".spv.dis") != std::string::npos ||
        filepath.find(".llvm.spv") != std::string::npos) {
        return SPIRVFormat::LLVM_SPIRV;
    }
    if (filepath.find(".spvasm") != std::string::npos || 
        filepath.find(".spv.asm") != std::string::npos) {
        return SPIRVFormat::SPIRV_TOOLS;
    }
    if (filepath.find(".vspv") != std::string::npos) {
        return SPIRVFormat::V_SPIRV;
    }
    
    // 根据内容判断 - 检查是否有任何行匹配各种格式
    std::istringstream iss(text);
    std::string line;
    
    while (std::getline(iss, line)) {
        line = trim(line);
        if (line.empty() || startsWith(line, ";") || startsWith(line, "\\") || startsWith(line, "//")) {
            continue;
        }
        
        // V 格式特征：// 注释 或 无 % 的数字 ID (如 "2:")
        std::regex v_comment_pattern("^//");
        std::regex v_id_pattern("^\\d+:");
        
        if (std::regex_search(line, v_comment_pattern) || 
            std::regex_search(line, v_id_pattern)) {
            // 进一步检查是否是 V 格式（无 % 前缀）
            std::regex llvm_id_pattern("^%\\d+:");
            if (!std::regex_search(line, llvm_id_pattern) && 
                std::regex_search(line, v_id_pattern)) {
                return SPIRVFormat::V_SPIRV;
            }
        }
        
        // LLVM 格式特征：%id: 或 id: Op...
        std::regex llvm_id_pattern("^%\\d+:");
        std::regex llvm_normal_pattern("^\\d+:\\s*Op");
        
        if (std::regex_search(line, llvm_id_pattern) || 
            std::regex_search(line, llvm_normal_pattern)) {
            return SPIRVFormat::LLVM_SPIRV;
        }
        
        // SPIRV-Tools 格式特征：%id = Op...
        std::regex spirv_tools_pattern("^%\\w+\\s*=\\s*Op");
        if (std::regex_search(line, spirv_tools_pattern)) {
            return SPIRVFormat::SPIRV_TOOLS;
        }
        
        // 如果第一行不是各种格式特征，继续检查
        // 不要立即返回，因为文件可能以 OpCapability 等开头
    }
    
    return SPIRVFormat::SPIRV_TOOLS;
}

void SPIRVInterpreter::parse(const std::string& text) {
    format_ = detectFormat("", text);
    instructions_.clear();
    
    std::istringstream iss(text);
    std::string line;
    int line_number = 0;
    
    while (std::getline(iss, line)) {
        line_number++;
        line = trim(line);
        
        // 跳过空行和注释
        if (line.empty() || startsWith(line, ";") || startsWith(line, "//") || startsWith(line, "\\")) {
            continue;
        }
        
        // 移除行内注释
        size_t commentPos = line.find(';');
        if (commentPos != std::string::npos) {
            line = trim(line.substr(0, commentPos));
        }
        
        if (line.empty()) continue;
        
        Instruction* instr = parseInstruction(line, line_number);
        if (instr) {
            instructions_.push_back(*instr);
        }
    }
}

Instruction* SPIRVInterpreter::parseInstruction(const std::string& line, int line_number) {
    auto instr = std::make_unique<Instruction>();
    instr->line_number = line_number;
    
    // 先 trim
    std::string processedLine = trim(line);
    
    // 处理 LLVM 格式：移除数字 ID 前的 % 前缀 (如 %8: -> 8:)
    if (format_ == SPIRVFormat::LLVM_SPIRV) {
        // %8: -> 8: (处理 ID 定义)
        std::regex id_def_pattern("^%(\\d+):");
        processedLine = std::regex_replace(processedLine, id_def_pattern, "$1:");
    }
    
    // LLVM 格式：id: type OpName operands
    // 匹配：17: 8 OpConstant 32 0 或 17: %8 OpConstant 32 0
    std::regex llvm_pattern("^(\\d+):\\s*(?:(%?\\d+)\\s+)?(Op\\w+)\\s*(.*)$");
    std::smatch match;
    
    if (std::regex_match(processedLine, match, llvm_pattern)) {
        instr->result_id = "%" + match[1].str();
        instr->opcode = match[3].str();
        std::string operands_str = trim(match[4].str());
        instr->operands = parseOperands(operands_str, instr->opcode);
        
        // 如果有类型 ID，添加到操作数开头
        if (match[2].matched) {
            std::string type_id_str = match[2].str();
            // 确保类型 ID 有 % 前缀
            if (type_id_str[0] != '%') {
                type_id_str = "%" + type_id_str;
            }
            instr->operands.insert(instr->operands.begin(), type_id_str);
        }
        return instr.release();
    }
    
    // SPIRV-Tools 格式：%result = OpName operands
    std::regex result_pattern("^(%\\w+)\\s*=\\s*(Op\\w+)\\s*(.*)$");
    if (std::regex_match(processedLine, match, result_pattern)) {
        instr->result_id = match[1].str();
        instr->opcode = match[2].str();
        std::string operands_str = trim(match[3].str());
        instr->operands = parseOperands(operands_str, instr->opcode);
        return instr.release();
    }
    
    // 没有结果 ID 的指令
    std::regex no_result_pattern("^(Op\\w+)\\s*(.*)$");
    if (std::regex_match(processedLine, match, no_result_pattern)) {
        instr->opcode = match[1].str();
        std::string operands_str = trim(match[2].str());
        instr->operands = parseOperands(operands_str, instr->opcode);
        return instr.release();
    }
    
    return nullptr;
}

std::vector<Operand> SPIRVInterpreter::parseOperands(const std::string& operands_str, 
                                                      const std::string& opcode) {
    std::vector<Operand> operands;
    if (operands_str.empty()) return operands;
    
    std::vector<std::string> tokens = tokenize(operands_str);
    
    for (size_t i = 0; i < tokens.size(); i++) {
        std::string token = trim(tokens[i]);
        if (token.empty()) continue;
        
        // 字符串（带引号）
        if (startsWith(token, "\"") && token.size() >= 2) {
            operands.push_back(token.substr(1, token.size() - 2));
        }
        // 纯数字 - 根据 opcode 判断是 ID 还是字面量
        else if (std::all_of(token.begin(), token.end(), ::isdigit)) {
            if (format_ == SPIRVFormat::LLVM_SPIRV) {
                // LLVM 格式需要根据上下文判断
                if (opcode == "OpTypeInt" && i == 0) {
                    operands.push_back(std::stoi(token));
                } else if (opcode == "OpTypeInt" && i == 1) {
                    operands.push_back(token);  // signedness 作为字符串保留
                } else if (opcode == "OpTypeFloat" && i == 0) {
                    operands.push_back(std::stoi(token));
                } else if (opcode == "OpTypeVector" && i == 1) {
                    operands.push_back(std::stoi(token));
                } else {
                    operands.push_back("%" + token);
                }
            } else {
                // SPIRV-Tools 格式，数字通常是字面量
                try {
                    operands.push_back(std::stoi(token));
                } catch (...) {
                    operands.push_back(token);
                }
            }
        }
        // ID 引用（% 开头）
        else if (startsWith(token, "%")) {
            operands.push_back(token);
        }
        // 十六进制
        else if (isHex(token)) {
            try {
                operands.push_back(std::stoi(token, nullptr, 16));
            } catch (...) {
                operands.push_back(token);
            }
        }
        // 浮点数
        else if (isNumeric(token)) {
            try {
                operands.push_back(std::stof(token));
            } catch (...) {
                operands.push_back(token);
            }
        }
        // 枚举值或其他
        else {
            operands.push_back(token);
        }
    }
    
    return operands;
}

std::vector<std::string> SPIRVInterpreter::tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::string current_token;
    bool in_quotes = false;
    
    for (size_t i = 0; i < text.size(); i++) {
        char c = text[i];
        
        if (c == '"' && (i == 0 || text[i-1] != '\\')) {
            in_quotes = !in_quotes;
            current_token += c;
        } else if (std::isspace(static_cast<unsigned char>(c)) && !in_quotes) {
            if (!current_token.empty()) {
                tokens.push_back(current_token);
                current_token.clear();
            }
        } else {
            current_token += c;
        }
    }
    
    if (!current_token.empty()) {
        tokens.push_back(current_token);
    }
    
    return tokens;
}

void SPIRVInterpreter::analyze() {
    for (const auto& instr : instructions_) {
        analyzeInstruction(instr);
    }
}

void SPIRVInterpreter::analyzeInstruction(const Instruction& instr) {
    const std::string& opcode = instr.opcode;
    
    // 类型定义
    if (startsWith(opcode, "OpType")) {
        analyzeTypeDefinition(instr);
    }
    // 变量定义
    else if (opcode == "OpVariable") {
        analyzeVariableDefinition(instr);
    }
    // 函数定义
    else if (opcode == "OpFunction") {
        analyzeFunctionDefinition(instr);
    }
    // 常量
    else if (opcode == "OpConstant" || opcode == "OpConstantTrue" || 
             opcode == "OpConstantFalse" || opcode == "OpSpecConstant") {
        analyzeConstant(instr);
    }
    // 名称
    else if (opcode == "OpName") {
        analyzeName(instr);
    }
}

void SPIRVInterpreter::analyzeTypeDefinition(const Instruction& instr) {
    if (instr.result_id.empty()) return;
    
    TypeDefinition type_def;
    type_def.id = instr.result_id;
    
    const std::string& opcode = instr.opcode;
    const auto& operands = instr.operands;
    
    if (opcode == "OpTypeVoid") {
        type_def.type_name = "void";
        type_def.description = tr("空类型，用于无返回值的函数", "Void type, for functions with no return value");
    } else if (opcode == "OpTypeBool") {
        type_def.type_name = "bool";
        type_def.description = tr("布尔类型，值为 true 或 false", "Boolean type, values true or false");
    } else if (opcode == "OpTypeInt") {
        int width = 32;
        if (!operands.empty() && std::holds_alternative<int>(operands[0])) {
            width = std::get<int>(operands[0]);
        }
        int signed_val = 0;
        if (operands.size() > 1) {
            if (std::holds_alternative<int>(operands[1])) {
                signed_val = std::get<int>(operands[1]);
            }
        }
        type_def.type_name = (signed_val ? "i" : "u") + std::to_string(width);
        type_def.details["width"] = std::to_string(width);
        type_def.details["signed"] = std::to_string(signed_val);
        type_def.description = (signed_val ? tr("有符号", "Signed") : tr("无符号", "Unsigned")) + 
                               std::to_string(width) + tr("位整数类型", "-bit integer type");
    } else if (opcode == "OpTypeFloat") {
        int width = 32;
        if (!operands.empty() && std::holds_alternative<int>(operands[0])) {
            width = std::get<int>(operands[0]);
        }
        type_def.type_name = "f" + std::to_string(width);
        type_def.details["width"] = std::to_string(width);
        type_def.description = std::to_string(width) + tr("位浮点数类型", "-bit floating-point type");
    } else if (opcode == "OpTypeVector") {
        std::string component_type = "%unknown";
        int count = 0;
        if (!operands.empty()) {
            if (std::holds_alternative<std::string>(operands[0])) {
                component_type = std::get<std::string>(operands[0]);
            } else if (std::holds_alternative<int>(operands[0])) {
                component_type = "%" + std::to_string(std::get<int>(operands[0]));
            }
        }
        if (operands.size() > 1 && std::holds_alternative<int>(operands[1])) {
            count = std::get<int>(operands[1]);
        }
        type_def.type_name = "vec" + std::to_string(count);
        type_def.details["component_type"] = component_type;
        type_def.details["count"] = std::to_string(count);
        type_def.description = std::to_string(count) + tr("维向量类型，元素类型为 ", "-dimension vector type, element type: ") + component_type;
    } else if (opcode == "OpTypePointer") {
        std::string storage_class = "Unknown";
        std::string pointee_type = "%unknown";
        if (!operands.empty() && std::holds_alternative<std::string>(operands[0])) {
            storage_class = std::get<std::string>(operands[0]);
        }
        if (operands.size() > 1) {
            if (std::holds_alternative<std::string>(operands[1])) {
                pointee_type = std::get<std::string>(operands[1]);
            } else if (std::holds_alternative<int>(operands[1])) {
                pointee_type = "%" + std::to_string(std::get<int>(operands[1]));
            }
        }
        type_def.type_name = "pointer";
        type_def.details["storage_class"] = storage_class;
        type_def.details["pointee_type"] = pointee_type;
        
        const auto& storage_map = (language_ == Language::Chinese) ? STORAGE_CLASS_DESCRIPTIONS : STORAGE_CLASS_DESCRIPTIONS_EN;
        auto storage_it = storage_map.find(storage_class);
        std::string storage_desc = (storage_it != storage_map.end()) ? 
                                   storage_it->second : storage_class;
        type_def.description = tr("指针类型，存储类：", "Pointer type, storage class: ") + storage_desc;
    } else if (opcode == "OpTypeFunction") {
        std::string return_type = "%unknown";
        if (!operands.empty()) {
            if (std::holds_alternative<std::string>(operands[0])) {
                return_type = std::get<std::string>(operands[0]);
            } else if (std::holds_alternative<int>(operands[0])) {
                return_type = "%" + std::to_string(std::get<int>(operands[0]));
            }
        }
        type_def.type_name = "function";
        type_def.details["return_type"] = return_type;
        type_def.details["param_count"] = std::to_string(operands.size() - 1);
        type_def.description = tr("函数类型，返回类型：", "Function type, return type: ") + return_type + 
                               tr(", 参数数量：", ", param count: ") + std::to_string(operands.size() - 1);
    } else {
        type_def.type_name = toLower(opcode.substr(6));  // Remove "OpType"
        type_def.description = getOpcodeDescription(opcode);
    }
    
    type_definitions_[instr.result_id] = type_def;
}

void SPIRVInterpreter::analyzeVariableDefinition(const Instruction& instr) {
    if (instr.result_id.empty()) return;
    
    VariableDefinition var_def;
    var_def.id = instr.result_id;
    
    const auto& operands = instr.operands;
    if (!operands.empty() && std::holds_alternative<std::string>(operands[0])) {
        var_def.type_id = std::get<std::string>(operands[0]);
    }
    if (operands.size() > 1 && std::holds_alternative<std::string>(operands[1])) {
        var_def.storage_class = std::get<std::string>(operands[1]);
    }
    
    const auto& storage_map = (language_ == Language::Chinese) ? STORAGE_CLASS_DESCRIPTIONS : STORAGE_CLASS_DESCRIPTIONS_EN;
    auto storage_it = storage_map.find(var_def.storage_class);
    std::string storage_desc = (storage_it != storage_map.end()) ? 
                               storage_it->second : var_def.storage_class;
    var_def.description = tr("变量，存储类：", "Variable, storage class: ") + storage_desc;
    
    variable_definitions_[instr.result_id] = var_def;
}

void SPIRVInterpreter::analyzeFunctionDefinition(const Instruction& instr) {
    if (instr.result_id.empty()) return;
    
    FunctionDefinition func_def;
    func_def.id = instr.result_id;
    
    const auto& operands = instr.operands;
    if (!operands.empty() && std::holds_alternative<std::string>(operands[0])) {
        func_def.return_type_id = std::get<std::string>(operands[0]);
    }
    if (operands.size() > 2 && std::holds_alternative<std::string>(operands[2])) {
        func_def.function_type_id = std::get<std::string>(operands[2]);
    }
    func_def.description = "函数定义";
    
    function_definitions_[instr.result_id] = func_def;
}

void SPIRVInterpreter::analyzeConstant(const Instruction& instr) {
    if (instr.result_id.empty()) return;
    
    const std::string& opcode = instr.opcode;
    const auto& operands = instr.operands;
    
    if (opcode == "OpConstantTrue") {
        constant_values_[instr.result_id] = "true";
    } else if (opcode == "OpConstantFalse") {
        constant_values_[instr.result_id] = "false";
    } else if (opcode == "OpConstant" && operands.size() > 1) {
        if (std::holds_alternative<float>(operands[1])) {
            constant_values_[instr.result_id] = std::to_string(std::get<float>(operands[1]));
        } else if (std::holds_alternative<int>(operands[1])) {
            constant_values_[instr.result_id] = std::to_string(std::get<int>(operands[1]));
        } else if (std::holds_alternative<std::string>(operands[1])) {
            constant_values_[instr.result_id] = std::get<std::string>(operands[1]);
        }
    }
}

void SPIRVInterpreter::analyzeName(const Instruction& instr) {
    const auto& operands = instr.operands;
    if (operands.size() >= 2) {
        std::string target_id;
        std::string name;
        
        if (std::holds_alternative<std::string>(operands[0])) {
            target_id = std::get<std::string>(operands[0]);
        }
        if (std::holds_alternative<std::string>(operands[1])) {
            name = std::get<std::string>(operands[1]);
        }
        
        if (!target_id.empty() && !name.empty()) {
            id_names_[target_id] = name;
        }
    }
}

std::string SPIRVInterpreter::getOpcodeDescription(const std::string& opcode) {
    const auto& desc_map = (language_ == Language::Chinese) ? OPCODE_DESCRIPTIONS : OPCODE_DESCRIPTIONS_EN;
    auto it = desc_map.find(opcode);
    return (it != desc_map.end()) ? it->second : tr("未知指令", "Unknown instruction");
}

std::string SPIRVInterpreter::operandToString(const Operand& operand) {
    if (std::holds_alternative<int>(operand)) {
        return std::to_string(std::get<int>(operand));
    } else if (std::holds_alternative<float>(operand)) {
        std::ostringstream oss;
        oss << std::get<float>(operand);
        return oss.str();
    } else if (std::holds_alternative<std::string>(operand)) {
        return std::get<std::string>(operand);
    }
    return "unknown";
}

std::string SPIRVInterpreter::explainOperand(const Operand& operand, 
                                              [[maybe_unused]] const std::string& opcode, 
                                              [[maybe_unused]] size_t index) {
    if (std::holds_alternative<std::string>(operand)) {
        std::string str_val = std::get<std::string>(operand);
        
        if (startsWith(str_val, "%")) {
            std::string ref_name = str_val;
            auto name_it = id_names_.find(str_val);
            if (name_it != id_names_.end()) {
                ref_name = name_it->second;
            }
            
            if (type_definitions_.count(str_val)) {
                return tr("类型引用：", "Type reference: ") + ref_name;
            } else if (variable_definitions_.count(str_val)) {
                return tr("变量引用：", "Variable reference: ") + ref_name;
            } else if (function_definitions_.count(str_val)) {
                return tr("函数引用：", "Function reference: ") + ref_name;
            } else {
                return tr("ID 引用：", "ID reference: ") + ref_name;
            }
        } else {
            const auto& storage_map = (language_ == Language::Chinese) ? STORAGE_CLASS_DESCRIPTIONS : STORAGE_CLASS_DESCRIPTIONS_EN;
            const auto& exec_map = (language_ == Language::Chinese) ? EXECUTION_MODEL_DESCRIPTIONS : EXECUTION_MODEL_DESCRIPTIONS_EN;
            if (storage_map.count(str_val)) {
                return tr("存储类：", "Storage class: ") + storage_map.at(str_val);
            } else if (exec_map.count(str_val)) {
                return tr("执行模型：", "Execution model: ") + exec_map.at(str_val);
            } else {
                return tr("标识符：", "Identifier: ") + str_val;
            }
        }
    } else if (std::holds_alternative<int>(operand)) {
        return tr("整数值", "Integer value");
    } else if (std::holds_alternative<float>(operand)) {
        return tr("浮点数值", "Floating-point value");
    }
    
    return tr("未知类型", "Unknown type");
}

// 继续输出相关函数...
void SPIRVInterpreter::explainModuleHeader(std::vector<std::string>& output) {
    std::vector<std::string> capabilities;
    std::string memory_model;
    
    for (const auto& instr : instructions_) {
        if (instr.opcode == "OpCapability") {
            for (const auto& op : instr.operands) {
                if (std::holds_alternative<std::string>(op)) {
                    capabilities.push_back(std::get<std::string>(op));
                }
            }
        } else if (instr.opcode == "OpMemoryModel" && instr.operands.size() >= 2) {
            std::string addr_model, mem_model;
            if (std::holds_alternative<std::string>(instr.operands[0])) {
                addr_model = std::get<std::string>(instr.operands[0]);
            }
            if (std::holds_alternative<std::string>(instr.operands[1])) {
                mem_model = std::get<std::string>(instr.operands[1]);
            }
            memory_model = addr_model + " " + mem_model;
        }
    }
    
    if (!capabilities.empty()) {
        std::ostringstream oss;
        for (size_t i = 0; i < capabilities.size(); i++) {
            if (i > 0) oss << ", ";
            oss << capabilities[i];
        }
        output.push_back(tr("  能力：", "  Capabilities: ") + oss.str());
    }
    
    if (!memory_model.empty()) {
        output.push_back(tr("  内存模型：", "  Memory Model: ") + memory_model);
    }
}

void SPIRVInterpreter::explainTypes(std::vector<std::string>& output) {
    if (type_definitions_.empty()) {
        output.push_back(tr("  (无类型定义)", "  (No type definitions)"));
        return;
    }
    
    for (const auto& [id, type_def] : type_definitions_) {
        std::string name = id;
        auto it = id_names_.find(id);
        if (it != id_names_.end()) {
            name = it->second;
        }
        
        std::ostringstream oss;
        oss << "  " << id << " (" << name << "): " << type_def.description;
        output.push_back(oss.str());
        
        if (!type_def.details.empty()) {
            for (const auto& [key, value] : type_def.details) {
                oss.str("");
                oss << "      - " << key << ": " << value;
                output.push_back(oss.str());
            }
        }
    }
}

void SPIRVInterpreter::explainConstants(std::vector<std::string>& output) {
    bool has_constants = false;
    
    for (const auto& instr : instructions_) {
        if (instr.opcode == "OpConstant" || instr.opcode == "OpConstantTrue" ||
            instr.opcode == "OpConstantFalse") {
            if (!instr.result_id.empty()) {
                has_constants = true;
                std::string name = instr.result_id;
                auto it = id_names_.find(instr.result_id);
                if (it != id_names_.end()) {
                    name = it->second;
                }
                
                std::string value = "unknown";
                auto cv_it = constant_values_.find(instr.result_id);
                if (cv_it != constant_values_.end()) {
                    value = cv_it->second;
                }
                
                std::ostringstream oss;
                oss << "  " << instr.result_id << " (" << name << ") = " << value;
                output.push_back(oss.str());
            }
        }
    }
    
    if (!has_constants) {
        output.push_back(tr("  (无常量定义)", "  (No constants defined)"));
    }
}

void SPIRVInterpreter::explainVariables(std::vector<std::string>& output) {
    if (variable_definitions_.empty()) {
        output.push_back(tr("  (无变量定义)", "  (No variables defined)"));
        return;
    }
    
    for (const auto& [id, var_def] : variable_definitions_) {
        std::string name = id;
        auto it = id_names_.find(id);
        if (it != id_names_.end()) {
            name = it->second;
        }
        
        std::ostringstream oss;
        oss << "  " << id << " (" << name << "): " << var_def.description;
        output.push_back(oss.str());
        output.push_back(tr("      - 类型：", "      - Type: ") + var_def.type_id);
    }
}

void SPIRVInterpreter::explainFunctions(std::vector<std::string>& output) {
    bool has_functions = false;
    
    for (const auto& instr : instructions_) {
        if (instr.opcode == "OpFunction") {
            if (!instr.result_id.empty()) {
                has_functions = true;
                std::string name = instr.result_id;
                auto it = id_names_.find(instr.result_id);
                if (it != id_names_.end()) {
                    name = it->second;
                }
                
                std::ostringstream oss;
                oss << "  " << instr.result_id << " (" << name << "): " << tr("函数", "Function");
                output.push_back(oss.str());
                
                std::string return_type = instr.operands.empty() ? 
                                         "unknown" : operandToString(instr.operands[0]);
                output.push_back(tr("      - 返回类型：", "      - Return Type: ") + return_type);
            }
        }
    }
    
    if (!has_functions) {
        output.push_back(tr("  (无函数定义)", "  (No functions defined)"));
    }
}

void SPIRVInterpreter::explainInstructions(std::vector<std::string>& output) {
    for (const auto& instr : instructions_) {
        std::string name = instr.result_id;
        if (!name.empty()) {
            auto it = id_names_.find(name);
            if (it != id_names_.end()) {
                name = it->second + " (" + name + ")";
            }
        }
        
        std::ostringstream oss;
        if (!instr.result_id.empty()) {
            oss << tr("  第", "  Line ") << instr.line_number << tr("行：", ": ") << instr.result_id 
                << " (" << (name.empty() ? instr.result_id : name) << ") = " << instr.opcode;
        } else {
            oss << tr("  第", "  Line ") << instr.line_number << tr("行：", ": ") << instr.opcode;
        }
        output.push_back(oss.str());
        
        output.push_back(tr("    语义：", "    Semantics: ") + getOpcodeDescription(instr.opcode));
        
        if (!instr.operands.empty()) {
            output.push_back(tr("    操作数:", "    Operands:"));
            for (size_t i = 0; i < instr.operands.size(); i++) {
                oss.str("");
                oss << "      [" << i << "] " << operandToString(instr.operands[i])
                    << " - " << explainOperand(instr.operands[i], instr.opcode, i);
                output.push_back(oss.str());
            }
        }
        
        output.push_back("");  // 空行分隔
    }
}

std::string SPIRVInterpreter::detectShaderType() {
    const auto& exec_map = (language_ == Language::Chinese) ? EXECUTION_MODEL_DESCRIPTIONS : EXECUTION_MODEL_DESCRIPTIONS_EN;
    for (const auto& instr : instructions_) {
        if (instr.opcode == "OpEntryPoint" && !instr.operands.empty()) {
            if (std::holds_alternative<std::string>(instr.operands[0])) {
                std::string exec_model = std::get<std::string>(instr.operands[0]);
                auto it = exec_map.find(exec_model);
                return (it != exec_map.end()) ? 
                       it->second : exec_model;
            }
        }
    }
    return tr("未知", "Unknown");
}

std::vector<std::string> SPIRVInterpreter::analyzeFeatures() {
    std::set<std::string> features;
    
    for (const auto& instr : instructions_) {
        const std::string& opcode = instr.opcode;
        
        if (opcode == "OpFMul" || opcode == "OpFAdd" || opcode == "OpFSub" || 
            opcode == "OpFDiv") {
            features.insert(tr("浮点运算", "Floating-point arithmetic"));
        } else if (opcode == "OpIMul" || opcode == "OpIAdd" || opcode == "OpISub" ||
                   opcode == "OpIDiv") {
            features.insert(tr("整数运算", "Integer arithmetic"));
        } else if (opcode == "OpConvertFToS" || opcode == "OpConvertFToU" ||
                   opcode == "OpConvertSToF" || opcode == "OpConvertUToF") {
            features.insert(tr("类型转换", "Type conversion"));
        } else if (opcode == "OpLoad") {
            features.insert(tr("内存读取", "Memory read"));
        } else if (opcode == "OpStore") {
            features.insert(tr("内存写入", "Memory write"));
        } else if (opcode.find("OpImage") != std::string::npos) {
            features.insert(tr("图像操作", "Image operations"));
        } else if (opcode == "OpAccessChain" || opcode == "OpInBoundsPtrAccessChain") {
            features.insert(tr("指针运算", "Pointer arithmetic"));
        } else if (opcode == "OpVectorShuffle" || opcode == "OpCompositeExtract") {
            features.insert(tr("向量操作", "Vector operations"));
        }
        
        // 检查装饰器中的饱和转换
        for (const auto& op : instr.operands) {
            if (std::holds_alternative<std::string>(op)) {
                std::string op_str = std::get<std::string>(op);
                if (op_str == "SaturatedConversion") {
                    features.insert(tr("饱和转换", "Saturated conversion"));
                }
            }
        }
    }
    
    return std::vector<std::string>(features.begin(), features.end());
}

std::vector<std::string> SPIRVInterpreter::analyzeResources() {
    std::set<std::string> resources;
    
    for (const auto& instr : instructions_) {
        if (instr.opcode == "OpDecorate") {
            for (size_t i = 0; i < instr.operands.size(); i++) {
                if (std::holds_alternative<std::string>(instr.operands[i])) {
                    std::string op_str = std::get<std::string>(instr.operands[i]);
                    if (op_str == "BuiltIn" && i + 1 < instr.operands.size()) {
                        if (std::holds_alternative<std::string>(instr.operands[i + 1])) {
                            std::string builtin = std::get<std::string>(instr.operands[i + 1]);
                            resources.insert(tr("内置变量 (", "Built-in variable (") + builtin + ")");
                        }
                    } else if (op_str == "DescriptorSet" || op_str == "Binding") {
                        resources.insert(tr("描述符绑定", "Descriptor binding"));
                    }
                }
            }
        }
    }
    
    for (const auto& [id, var_def] : variable_definitions_) {
        const std::string& sc = var_def.storage_class;
        if (sc == "Uniform") resources.insert(tr("Uniform 缓冲区", "Uniform buffer"));
        else if (sc == "StorageBuffer") resources.insert(tr("存储缓冲区", "Storage buffer"));
        else if (sc == "Input") resources.insert(tr("输入变量", "Input variable"));
        else if (sc == "Output") resources.insert(tr("输出变量", "Output variable"));
        else if (sc == "CrossWorkgroup") resources.insert(tr("工作组共享内存", "Workgroup shared memory"));
    }
    
    return std::vector<std::string>(resources.begin(), resources.end());
}

std::vector<std::string> SPIRVInterpreter::analyzeDataTypes() {
    std::set<std::string> types;
    
    for (const auto& [id, type_def] : type_definitions_) {
        const std::string& tn = type_def.type_name;
        
        if (tn.find("int") != std::string::npos || tn[0] == 'i' || tn[0] == 'u') {
            types.insert(tr("整数", "Integer"));
        } else if (tn.find("float") != std::string::npos || tn[0] == 'f') {
            auto it = type_def.details.find("width");
            if (it != type_def.details.end()) {
                if (it->second == "16") types.insert(tr("半精度浮点 (F16)", "Half-precision float (F16)"));
                else if (it->second == "32") types.insert(tr("单精度浮点 (F32)", "Single-precision float (F32)"));
                else if (it->second == "64") types.insert(tr("双精度浮点 (F64)", "Double-precision float (F64)"));
            }
        } else if (tn.find("vec") != std::string::npos) {
            types.insert(tr("向量", "Vector"));
        } else if (tn.find("mat") != std::string::npos) {
            types.insert(tr("矩阵", "Matrix"));
        } else if (tn == "pointer") {
            types.insert(tr("指针", "Pointer"));
        } else if (tn == "array") {
            types.insert(tr("数组", "Array"));
        } else if (tn == "struct") {
            types.insert(tr("结构体", "Struct"));
        }
    }
    
    return std::vector<std::string>(types.begin(), types.end());
}

std::string SPIRVInterpreter::getEntryName() {
    for (const auto& instr : instructions_) {
        if (instr.opcode == "OpEntryPoint" && instr.operands.size() >= 2) {
            for (size_t i = 1; i < instr.operands.size(); i++) {
                if (std::holds_alternative<std::string>(instr.operands[i])) {
                    std::string name = std::get<std::string>(instr.operands[i]);
                    if (!startsWith(name, "%")) {
                        return name;
                    }
                }
            }
        }
    }
    return tr("未知", "Unknown");
}

std::string SPIRVInterpreter::generateDescription() {
    std::string shader_type = detectShaderType();
    auto features = analyzeFeatures();
    
    std::ostringstream desc;
    desc << tr("这是一个", "This is a ") << shader_type;
    
    if (std::find(features.begin(), features.end(), tr("饱和转换", "Saturated conversion")) != features.end()) {
        desc << tr("，执行饱和转换操作", ", performing saturated conversion operations");
    } else if (std::find(features.begin(), features.end(), tr("类型转换", "Type conversion")) != features.end()) {
        desc << tr("，执行数据类型转换", ", performing data type conversion");
    } else if (std::find(features.begin(), features.end(), tr("浮点运算", "Floating-point arithmetic")) != features.end()) {
        desc << tr("，执行浮点运算", ", performing floating-point arithmetic");
    } else if (std::find(features.begin(), features.end(), tr("整数运算", "Integer arithmetic")) != features.end()) {
        desc << tr("，执行整数运算", ", performing integer arithmetic");
    }
    
    bool has_read = std::find(features.begin(), features.end(), tr("内存读取", "Memory read")) != features.end();
    bool has_write = std::find(features.begin(), features.end(), tr("内存写入", "Memory write")) != features.end();
    if (has_read && has_write) {
        desc << tr("，包含内存读写操作", ", including memory read/write operations");
    }
    
    if (std::find(features.begin(), features.end(), tr("图像操作", "Image operations")) != features.end()) {
        desc << tr("，处理图像/纹理数据", ", processing image/texture data");
    }
    
    desc << tr("。", ".");
    return desc.str();
}

void SPIRVInterpreter::explainModuleSummary(std::vector<std::string>& output) {
    output.push_back(tr("  着色器类型：", "  Shader Type: ") + detectShaderType());
    
    auto features = analyzeFeatures();
    if (!features.empty()) {
        std::ostringstream oss;
        for (size_t i = 0; i < features.size(); i++) {
            if (i > 0) oss << ", ";
            oss << features[i];
        }
        output.push_back(tr("  主要功能：", "  Main Features: ") + oss.str());
    }
    
    auto resources = analyzeResources();
    if (!resources.empty()) {
        std::ostringstream oss;
        for (size_t i = 0; i < resources.size(); i++) {
            if (i > 0) oss << ", ";
            oss << resources[i];
        }
        output.push_back(tr("  使用资源：", "  Resources Used: ") + oss.str());
    }
    
    auto data_types = analyzeDataTypes();
    if (!data_types.empty()) {
        std::ostringstream oss;
        for (size_t i = 0; i < data_types.size(); i++) {
            if (i > 0) oss << ", ";
            oss << data_types[i];
        }
        output.push_back(tr("  数据类型：", "  Data Types: ") + oss.str());
    }
    
    std::string entry_name = getEntryName();
    if (entry_name != tr("未知", "Unknown")) {
        output.push_back(tr("  入口函数：", "  Entry Point: ") + entry_name);
    }
    
    output.push_back("");
    output.push_back(tr("  描述：", "  Description: ") + generateDescription());
}

std::string SPIRVInterpreter::explain() {
    std::vector<std::string> output;
    
    output.push_back("================================================================================");
    output.push_back(tr("SPIR-V 模块语义解释", "SPIR-V Module Semantic Explanation"));
    output.push_back("================================================================================");
    output.push_back("");
    
    std::string format_str;
    if (format_ == SPIRVFormat::LLVM_SPIRV) {
        format_str = "llvm-spirv";
    } else if (format_ == SPIRVFormat::V_SPIRV) {
        format_str = "v-spirv";
    } else {
        format_str = "spirv-tools";
    }
    output.push_back(tr("检测格式：", "Detected Format: ") + format_str);
    output.push_back(tr("指令数量：", "Instruction Count: ") + std::to_string(instructions_.size()));
    output.push_back("");
    
    output.push_back(tr("【模块概览】", "[Module Overview]"));
    explainModuleHeader(output);
    output.push_back("");
    
    output.push_back(tr("【类型定义】", "[Type Definitions]"));
    explainTypes(output);
    output.push_back("");
    
    output.push_back(tr("【常量定义】", "[Constant Definitions]"));
    explainConstants(output);
    output.push_back("");
    
    output.push_back(tr("【变量定义】", "[Variable Definitions]"));
    explainVariables(output);
    output.push_back("");
    
    output.push_back(tr("【函数定义】", "[Function Definitions]"));
    explainFunctions(output);
    output.push_back("");
    
    output.push_back(tr("【指令详解】", "[Instruction Details]"));
    explainInstructions(output);
    output.push_back("");
    
    output.push_back(tr("【模块功能分析】", "[Module Analysis]"));
    explainModuleSummary(output);
    output.push_back("");
    
    std::ostringstream result;
    for (size_t i = 0; i < output.size(); i++) {
        result << output[i];
        if (i < output.size() - 1) result << "\n";
    }
    
    return result.str();
}

} // namespace spirv
