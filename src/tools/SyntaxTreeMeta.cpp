//
// Created by Ozan Kranda on 05.03.2026.
//

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

namespace kog_tools {
    static std::vector<std::string> splitFields(const std::string &fieldList) {
        std::vector<std::string> result;
        size_t start = 0;
        size_t pos;
        while ((pos = fieldList.find(", ", start)) != std::string::npos) {
            result.push_back(fieldList.substr(start, pos - start));
            start = pos + 2;
        }
        result.push_back(fieldList.substr(start));
        return result;
    }

    void defineType(std::ofstream &outFile, const std::string &className, const std::string &fieldList) {
        outFile << "struct " << className << " {\n";
        const std::vector<std::string> fields = splitFields(fieldList);

        for (const auto &field: fields) {
            outFile << "  " << field << ";\n";
        }

        outFile << "\n  " << className << "(" << fieldList << ")\n    : ";
        std::string sep;
        for (const auto &field: fields) {
            const std::string name = field.substr(field.rfind(' ') + 1);
            outFile << sep << name << "{std::move(" << name << ")}";
            sep = ", ";
        }
        outFile << " {}\n};\n\n";
    }

    void defineTree(const std::string &outFolder, const std::string &fileName,
                    const std::vector<std::string> &typeNames) {
        std::ofstream outFile(outFolder + "/" + fileName);
        if (!outFile.is_open()) {
            std::cerr << "Could not open file " << fileName << std::endl;
            std::exit(-1);
        }

        std::string baseName = fileName.substr(0, fileName.find_last_of('.'));

        std::string upCaseName = baseName;
        std::ranges::transform(upCaseName, upCaseName.begin(), ::toupper);

        const std::string guard = "KOG_LANG_" + upCaseName + "_H";

        outFile << "#ifndef " << guard << "\n#define " << guard << "\n\n";
        outFile << "#include <string>\n";
        outFile << "#include <variant>\n";
        outFile << "#include <optional>\n";

        outFile << "#include <memory>\n";
        outFile << "#include <vector>\n";
        outFile << "#include \"Token.h\"\n\n";

        for (const auto &type: typeNames) {
            outFile << "struct " << type.substr(0, type.find(' ')) << ";\n";
        }
        outFile << "\n";

        outFile << "using " << baseName << " = std::variant<";
        std::string sep;
        for (const auto &type: typeNames) {
            outFile << sep << type.substr(0, type.find(' '));
            sep = ", ";
        }
        outFile << ">;\n\n";

        for (const std::string &type: typeNames) {
            const std::string className = type.substr(0, type.find(' '));
            const std::string fields = type.substr(type.find(": ") + 2);
            defineType(outFile, className, fields);
        }

        outFile << "#endif // " << guard << "\n";
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <output_folder>" << std::endl;
        return 1;
    }
    std::string outputFolder = argv[1];

    kog_tools::defineTree(outputFolder, "Expr.h", {
                              "Assign     : Token name, std::unique_ptr<Expr> value",
                              "Binary     : std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right",
                              "Grouping   : std::unique_ptr<Expr> expression",
                              "LiteralExp : Literal value",
                              "Logical    : std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right",
                              "Call       : std::unique_ptr<Expr> callee, Token op, std::unique_ptr<std::vector<Expr>> args",
                              "Get        : std::unique_ptr<Expr> object, Token name",
                              "Set        : std::unique_ptr<Expr> object, Token name, std::unique_ptr<Expr> value",
                              "Unary      : Token op, std::unique_ptr<Expr> right",
                              "Variable   : Token name",
                              "This       : Token keyword",
                              "Super       : Token keyword, Token methodName",


                          });

    kog_tools::defineTree(outputFolder, "Stat.h", {
                              "Block          : std::unique_ptr<std::vector<Stat>> statements",
                              "If             : std::unique_ptr<Expr> condition, std::unique_ptr<Stat> thenBlock, std::optional<std::unique_ptr<Stat>> elseBlock",
                              "Print          : std::unique_ptr<Expr> expression",
                              "Class : Token name, std::unique_ptr<std::vector<Function>> methods,  std::optional<Expr> superClass",
                              "Expression     : std::unique_ptr<Expr> expression",
                              "Function   : Token name, std::vector<Token> params, std::unique_ptr<std::vector<Stat>> body",
                              "Return : Token key, std::unique_ptr<Expr> value",
                              "Var            : Token name, std::optional<Expr> initializer",
                              "While      : std::unique_ptr<Expr> condition, std::unique_ptr<Stat> execBlock"

                          });
}

/*
*
* struct Block {
*    std::unique_ptr<std::vector<Stat>> statements;
*
*       explicit Block(std::vector<Stat> statements) :
*           statements{std::make_unique<std::vector<Stat>>(std::move(statements))} {}
*};
*/
