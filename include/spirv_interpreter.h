#ifndef SPIRV_INTERPRETER_H
#define SPIRV_INTERPRETER_H

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <variant>
#include <memory>

namespace spirv {

// 操作数类型
using Operand = std::variant<int, float, std::string>;

// SPIR-V 指令
struct Instruction {
    std::string result_id;
    std::string opcode;
    std::vector<Operand> operands;
    int line_number;
};

// 类型定义
struct TypeDefinition {
    std::string id;
    std::string type_name;
    std::map<std::string, std::string> details;
    std::string description;
};

// 变量定义
struct VariableDefinition {
    std::string id;
    std::string type_id;
    std::string storage_class;
    std::string initializer;
    std::string description;
};

// 函数定义
struct FunctionDefinition {
    std::string id;
    std::string return_type_id;
    std::string function_type_id;
    std::vector<std::string> parameters;
    std::string description;
};

// SPIR-V 格式类型
enum class SPIRVFormat {
    SPIRV_TOOLS,
    LLVM_SPIRV,
    V_SPIRV
};

// 输出语言
enum class Language {
    Chinese,
    English
};

// 主解释器类
class SPIRVInterpreter {
public:
    SPIRVInterpreter();
    
    // 解析 SPIR-V 文本
    void parse(const std::string& text);
    
    // 分析指令
    void analyze();
    
    // 生成解释输出
    std::string explain();
    
    // 设置输出语言
    void setLanguage(Language lang) { language_ = lang; }
    
    // 获取指令数量
    size_t getInstructionCount() const { return instructions_.size(); }
    
    // 获取检测到的格式
    SPIRVFormat getFormat() const { return format_; }

private:
    // 解析相关
    Instruction* parseInstruction(const std::string& line, int line_number);
    std::vector<Operand> parseOperands(const std::string& operands_str, 
                                         const std::string& opcode);
    std::vector<std::string> tokenize(const std::string& text);
    
    // 分析相关
    void analyzeInstruction(const Instruction& instr);
    void analyzeTypeDefinition(const Instruction& instr);
    void analyzeVariableDefinition(const Instruction& instr);
    void analyzeFunctionDefinition(const Instruction& instr);
    void analyzeConstant(const Instruction& instr);
    void analyzeName(const Instruction& instr);
    
    // 输出生成相关
    void explainModuleHeader(std::vector<std::string>& output);
    void explainTypes(std::vector<std::string>& output);
    void explainConstants(std::vector<std::string>& output);
    void explainVariables(std::vector<std::string>& output);
    void explainFunctions(std::vector<std::string>& output);
    void explainInstructions(std::vector<std::string>& output);
    void explainModuleSummary(std::vector<std::string>& output);
    
    // 辅助函数
    std::string getOpcodeDescription(const std::string& opcode);
    std::string explainOperand(const Operand& operand, const std::string& opcode, size_t index);
    std::string operandToString(const Operand& operand);
    std::string detectShaderType();
    std::vector<std::string> analyzeFeatures();
    std::vector<std::string> analyzeResources();
    std::vector<std::string> analyzeDataTypes();
    std::string getEntryName();
    std::string generateDescription();
    
    // 语言相关
    std::string tr(const std::string& zh, const std::string& en) const;
    
    // 数据存储
    std::vector<Instruction> instructions_;
    std::map<std::string, TypeDefinition> type_definitions_;
    std::map<std::string, VariableDefinition> variable_definitions_;
    std::map<std::string, FunctionDefinition> function_definitions_;
    std::map<std::string, std::string> id_names_;
    std::map<std::string, std::string> constant_values_;
    
    SPIRVFormat format_ = SPIRVFormat::SPIRV_TOOLS;
    Language language_ = Language::Chinese;
    
    // 指令描述映射
    static const std::map<std::string, std::string> OPCODE_DESCRIPTIONS;
    static const std::map<std::string, std::string> OPCODE_DESCRIPTIONS_EN;
    static const std::map<std::string, std::string> STORAGE_CLASS_DESCRIPTIONS;
    static const std::map<std::string, std::string> STORAGE_CLASS_DESCRIPTIONS_EN;
    static const std::map<std::string, std::string> EXECUTION_MODEL_DESCRIPTIONS;
    static const std::map<std::string, std::string> EXECUTION_MODEL_DESCRIPTIONS_EN;
};

// 格式检测函数
SPIRVFormat detectFormat(const std::string& filepath, const std::string& text);

} // namespace spirv

#endif // SPIRV_INTERPRETER_H
