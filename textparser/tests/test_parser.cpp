#include <cassert>
#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

#include "../include/ast_printer.h"
#include "../include/parser.h"
#include "../../lexicalAnalyzer.h"

static void testSimpleVariable() {
    const std::string code = "let x = 10;";
    try {
        trans::Lexer lexer(code);
        trans::Parser parser(lexer.tokenize());
        auto program = parser.parseProgram();

        assert(program != nullptr);

        if (!parser.diagnostics().empty()) {
            std::cerr << "Diagnostics for '" << code << "':\n";
            for (const auto& diag : parser.diagnostics()) {
                std::cerr << "  - " << diag.message << "\n";
            }
        }

        assert(parser.diagnostics().empty());
        assert(!program->children().empty());
    }
    catch (const std::exception& e) {
        std::cerr << "Exception for '" << code << "':\n";
        std::cerr << "  - " << e.what() << "\n";
        assert(false);
    }
}

static void testFunction() {
    const std::string code = "function main() { return 0; }";
    try {
        trans::Lexer lexer(code);
        trans::Parser parser(lexer.tokenize());
        auto program = parser.parseProgram();

        assert(program != nullptr);

        if (!parser.diagnostics().empty()) {
            std::cerr << "Diagnostics for '" << code << "':\n";
            for (const auto& diag : parser.diagnostics()) {
                std::cerr << "  - " << diag.message << "\n";
            }
        }

        assert(parser.diagnostics().empty());
    }
    catch (const std::exception& e) {
        std::cerr << "Exception for '" << code << "':\n";
        std::cerr << "  - " << e.what() << "\n";
        assert(false);
    }
}

static void testSyntaxError() {
    const std::string code = "function main( { return 0; }";
    try {
        trans::Lexer lexer(code);
        trans::Parser parser(lexer.tokenize());
        auto program = parser.parseProgram();

        assert(program != nullptr);

        if (!parser.diagnostics().empty()) {
            std::cerr << "Diagnostics for '" << code << "':\n";
            for (const auto& diag : parser.diagnostics()) {
                std::cerr << "  - " << diag.message << "\n";
            }
        }

        assert(!parser.diagnostics().empty());
    }
    catch (const std::exception& e) {
        std::cerr << "Expected error: " << e.what() << "\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    trans::AstPrinter printer;

    std::vector<std::string> testCases = {
        "let x = 10;",
        "function main() { return 0; }",
        "const y = x + 5.0;",
        "function foo(a, b) { let res = a - b; }"
    };

    for (const auto& code : testCases) {
        std::cout << "========================================\n";
        std::cout << "Input: " << code << "\n";
        std::cout << "========================================\n";

        try {
            trans::Lexer lexer(code);
            auto tokens = lexer.tokenize();

            trans::Parser parser(tokens);
            auto program = parser.parseProgram();

            if (!parser.diagnostics().empty()) {
                std::cerr << "Diagnostics:\n";
                for (const auto& diag : parser.diagnostics()) {
                    std::cerr << "  - " << diag.message << "\n";
                }
                std::cerr << "\n";
                continue;
            }

            printer.print(*program, std::cout);
            std::cout << "\n\n";

        }
        catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n\n";
        }
    }

    return 0;
}
