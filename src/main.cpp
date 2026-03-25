#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>

#include "Scanner.h"
#include "ErrorRep.h"
#include "Interpreter.h"
#include "Parser.h"
#include "Resolver.h"

namespace kog {
    static int run(const std::string& source, bool dumpTokens = false) {
        Scanner scanner(source);
        const auto tokens = scanner.scanTokens();
        if (hadError) return 65;

        if (dumpTokens) {
            for (const auto& token : tokens)
                std::cout << token << "\n";
        }

        Parser parser(tokens);
        std::vector<Stat> stats = parser.parse();
        if (hadError) return 65;
        if (stats.empty()) return 65;

        Interpreter interpreter{};
        Resolver resolver{interpreter};
        resolver.resolve(stats);
        if (hadError) return 65;

        interpreter.interpret(stats);
        if (hadError) return 70;

        return 0;
    }

    static void runFile(const std::string& path, bool dumpTokens = false) {
        std::ifstream file(path);
        if (!file) {
            std::cerr << "Could not open file: " << path << "\n";
            std::exit(74);
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();
        run(buffer.str(), dumpTokens);

        if (hadError) std::exit(65);
        if (hadRunError) std::exit(70);
    }

    static void runPrompt() {
        std::string line;
        while (true) {
            std::cout << "> ";
            if (!std::getline(std::cin, line)) break;
            run(line);
            hadError = false;
        }
    }
}

int main(int argc, char* argv[]) {
    bool dumpTokens = false;
    std::string script;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--dump-tokens") {
            dumpTokens = true;
        } else if (script.empty()) {
            script = arg;
        } else {
            std::cerr << "Usage: kog [--dump-tokens] [script]\n";
            return 64;
        }
    }

    if (!script.empty()) {
        kog::runFile(script, dumpTokens);
    } else {
        kog::runPrompt();
    }
}