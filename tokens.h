#pragma once

#include "stdfx.h"

namespace trans {
    enum class TokenType {
        Keyword,
        Identifier,
        Integer,
        Float,
        StringLiteral,
        CharLiteral,
        Operator,
        Delimiter,
        Comment,
        Unknown
    };

    struct Token {
        TokenType type;
        std::string value;
        int line;
        int column;
    };

    inline std::string tokenTypeName(TokenType type) {
        switch (type) {
        case TokenType::Keyword: return "KEYWORD";
        case TokenType::Identifier: return "IDENTIFIER";
        case TokenType::Integer: return "INTEGER";
        case TokenType::Float: return "FLOAT";
        case TokenType::StringLiteral: return "STRING";
        case TokenType::CharLiteral: return "CHAR";
        case TokenType::Operator: return "OPERATOR";
        case TokenType::Delimiter: return "DELIMITER";
        case TokenType::Comment: return "COMMENT";
        case TokenType::Unknown: return "UNKNOWN";
        }
        return "UNKNOWN";
    }
}