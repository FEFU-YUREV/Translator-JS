#pragma once

#include "stdfx.h"
#include "tokens.h"

namespace trans {

    class Lexer {

    private:
        std::string jsCode;

        static const std::set<std::string>& getKeywords() {
            static const std::set<std::string> keywords = {
                "async", "await", "break", "case", "catch", "class", "const", "continue",
                "default", "delete", "do", "else", "export", "extends", "false", "finally",
                "for", "function", "if", "import", "in", "instanceof",
                "let", "new", "null", "of", "return", "static", "super", "switch",
                "this", "throw", "true", "try", "typeof", "undefined", "var", "void",
                "while", "yield"
            };
            return keywords;
        }

        static const std::set<std::string>& getTripleOperators() {
            static const std::set<std::string> tripleOperators = {
                "===", "!=="
            };
            return tripleOperators;
        }

        static const std::set<std::string>& getMultiOperators() {
            static const std::set<std::string> multiOperators = {
                "++", "--", "==", "!=", "<=", ">=", "&&", "||", "+=", "-=", "*=",
                "/=", "%=", "<<", ">>", "&=", "|=", "^=", "**"
            };
            return multiOperators;
        }

        static const std::set<char>& getSingleOperators() {
            static const std::set<char> singleOperators = {
                '+', '-', '*', '/', '%', '=', '<', '>', '!', '&', '|', '^', '~', '?', ':'
            };
            return singleOperators;
        }

        static const std::set<char>& getDelimiters() {
            static const std::set<char> delimiters = {
                '(', ')', '{', '}', '[', ']', ';', ',', '.'
            };
            return delimiters;
        }

        bool isIdentifierStart(char ch) const {
            return std::isalpha(static_cast<unsigned char>(ch)) || ch == '_' || ch == '$';
        }

        bool isIdentifierPart(char ch) const {
            return std::isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '$';
        }

        bool startsWith(const std::string& text, std::size_t pos, const std::string& value) const {
            return text.compare(pos, value.size(), value) == 0;
        }

        std::vector<Token> tokenizeSource(const std::string& source) const {
            std::vector<Token> tokens;
            int line = 1;
            int column = 1;
            std::size_t i = 0;

            while (i < source.size()) {
                char ch = source[i];

                if (ch == ' ' || ch == '\t' || ch == '\r') {
                    ++i;
                    ++column;
                    continue;
                }

                if (ch == '\n') {
                    ++i;
                    ++line;
                    column = 1;
                    continue;
                }

                int tokenLine = line;
                int tokenColumn = column;

                // Single-line comment
                if (startsWith(source, i, "//")) {
                    std::string value;
                    while (i < source.size() && source[i] != '\n') {
                        value += source[i++];
                        ++column;
                    }
                    tokens.push_back({ TokenType::Comment, value, tokenLine, tokenColumn });
                    continue;
                }

                // Multi-line comment
                if (startsWith(source, i, "/*")) {
                    std::string value;
                    value += source[i++];
                    value += source[i++];
                    column += 2;
                    while (i < source.size() && !startsWith(source, i, "*/")) {
                        value += source[i];
                        if (source[i] == '\n') {
                            ++line;
                            column = 1;
                        }
                        else {
                            ++column;
                        }
                        ++i;
                    }
                    if (i < source.size()) {
                        value += source[i++];
                        value += source[i++];
                        column += 2;
                    }
                    tokens.push_back({ TokenType::Comment, value, tokenLine, tokenColumn });
                    continue;
                }

                // String literal (double quotes)
                if (ch == '"') {
                    std::string value;
                    value += source[i++];
                    ++column;
                    while (i < source.size()) {
                        value += source[i];
                        if (source[i] == '\\' && i + 1 < source.size()) {
                            value += source[i + 1];
                            i += 2;
                            column += 2;
                            continue;
                        }
                        if (source[i] == '"') {
                            ++i;
                            ++column;
                            break;
                        }
                        if (source[i] == '\n') {
                            ++line;
                            column = 1;
                        }
                        else {
                            ++column;
                        }
                        ++i;
                    }
                    tokens.push_back({ TokenType::StringLiteral, value, tokenLine, tokenColumn });
                    continue;
                }

                // String literal (single quotes)
                if (ch == '\'') {
                    std::string value;
                    value += source[i++];
                    ++column;
                    while (i < source.size()) {
                        value += source[i];
                        if (source[i] == '\\' && i + 1 < source.size()) {
                            value += source[i + 1];
                            i += 2;
                            column += 2;
                            continue;
                        }
                        if (source[i] == '\'') {
                            ++i;
                            ++column;
                            break;
                        }
                        ++i;
                        ++column;
                    }
                    tokens.push_back({ TokenType::StringLiteral, value, tokenLine, tokenColumn });
                    continue;
                }

                // Template literal (backtick)
                if (ch == '`') {
                    std::string value;
                    value += source[i++];
                    ++column;
                    while (i < source.size()) {
                        value += source[i];
                        if (source[i] == '\\' && i + 1 < source.size()) {
                            value += source[i + 1];
                            i += 2;
                            column += 2;
                            continue;
                        }
                        if (source[i] == '`') {
                            ++i;
                            ++column;
                            break;
                        }
                        if (source[i] == '\n') {
                            ++line;
                            column = 1;
                        }
                        else {
                            ++column;
                        }
                        ++i;
                    }
                    tokens.push_back({ TokenType::StringLiteral, value, tokenLine, tokenColumn });
                    continue;
                }

                // Number literal
                if (std::isdigit(static_cast<unsigned char>(ch))) {
                    std::string value;
                    bool hasDot = false;
                    while (i < source.size() &&
                        (std::isdigit(static_cast<unsigned char>(source[i])) || source[i] == '.')) {
                        if (source[i] == '.') {
                            if (hasDot) break;
                            hasDot = true;
                        }
                        value += source[i++];
                        ++column;
                    }
                    tokens.push_back({ hasDot ? TokenType::Float : TokenType::Integer, value, tokenLine, tokenColumn });
                    continue;
                }

                // Identifier or keyword
                if (isIdentifierStart(ch)) {
                    std::string value;
                    while (i < source.size() && isIdentifierPart(source[i])) {
                        value += source[i++];
                        ++column;
                    }
                    TokenType type = getKeywords().count(value) ? TokenType::Keyword : TokenType::Identifier;
                    tokens.push_back({ type, value, tokenLine, tokenColumn });
                    continue;
                }

                // Three-character operators (===, !==)
                if (i + 2 < source.size()) {
                    std::string triple = source.substr(i, 3);
                    if (getTripleOperators().count(triple)) {
                        tokens.push_back({ TokenType::Operator, triple, tokenLine, tokenColumn });
                        i += 3;
                        column += 3;
                        continue;
                    }
                }

                // Two-character operators
                if (i + 1 < source.size()) {
                    std::string pair = source.substr(i, 2);
                    if (getMultiOperators().count(pair)) {
                        tokens.push_back({ TokenType::Operator, pair, tokenLine, tokenColumn });
                        i += 2;
                        column += 2;
                        continue;
                    }
                }

                // Single-character operators
                if (getSingleOperators().count(ch)) {
                    tokens.push_back({ TokenType::Operator, std::string(1, ch), tokenLine, tokenColumn });
                    ++i;
                    ++column;
                    continue;
                }

                // Delimiters
                if (getDelimiters().count(ch)) {
                    tokens.push_back({ TokenType::Delimiter, std::string(1, ch), tokenLine, tokenColumn });
                    ++i;
                    ++column;
                    continue;
                }

                tokens.push_back({ TokenType::Unknown, std::string(1, ch), tokenLine, tokenColumn });
                ++i;
                ++column;
            }

            return tokens;
        }

        std::string replaceAll(std::string text, const std::string& from, const std::string& to) const {
            std::size_t pos = 0;
            while ((pos = text.find(from, pos)) != std::string::npos) {
                text.replace(pos, from.size(), to);
                pos += to.size();
            }
            return text;
        }

        void printTokenTable(const std::vector<Token>& tokens) const {
            std::cout << "TOKEN TABLE\n";
            std::cout << std::left
                << std::setw(5) << "No"
                << std::setw(16) << "Token type"
                << std::setw(28) << "Value"
                << std::setw(8) << "Line"
                << "Column\n";
            std::cout << std::string(65, '-') << "\n";

            for (std::size_t i = 0; i < tokens.size(); ++i) {
                std::string value = tokens[i].value;
                value = replaceAll(value, "\n", "\\n");
                value = replaceAll(value, "\t", "\\t");

                std::cout << std::left
                    << std::setw(5) << i + 1
                    << std::setw(16) << tokenTypeName(tokens[i].type)
                    << std::setw(28) << value
                    << std::setw(8) << tokens[i].line
                    << tokens[i].column << "\n";
            }
        }

    public:

        Lexer(std::string code) : jsCode(code) {}
        Lexer() : jsCode("") {}

        std::vector<Token> tokenize() const {
            return tokenizeSource(jsCode);
        }

        void start() {
            std::vector<Token> tokens = tokenizeSource(jsCode);
            printTokenTable(tokens);
        }

        void updateCode(std::string code) { jsCode = code; }
    };
}