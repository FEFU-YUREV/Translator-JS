#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "ast_node.h"
#include "../../tokens.h"

namespace trans {

    struct ParseError {
        std::string message;
        int line = 0;
        int column = 0;
    };

    class Parser {
    public:
        explicit Parser(std::vector<Token> tokens);

        std::unique_ptr<ProgramNode> parseProgram();
        const std::vector<ParseError>& diagnostics() const;

    private:
        std::vector<Token> tokens_;
        std::vector<ParseError> diagnostics_;
        std::size_t position_;

        const Token& current() const;
        const Token& previous() const;
        const Token& peek(std::size_t offset = 1) const;
        bool atEnd() const;

        bool check(TokenType type, const std::string& value = {}) const;
        bool checkValue(const std::string& value) const;
        bool match(TokenType type, const std::string& value = {});
        bool matchValue(const std::string& value);
        bool matchKeyword(const std::string& value);

        const Token& advance();
        const Token& consume(TokenType type, const std::string& value, const std::string& message);
        const Token& consumeValue(const std::string& value, const std::string& message);

        void skipTrivia();
        void synchronize();
        void reportError(const std::string& message, const Token& token);
        [[noreturn]] void raiseError(const std::string& message) const;

        bool isVarKeyword() const;
        bool isDeclarationStart() const;

        std::unique_ptr<AstNode> parseTopLevelItem();
        std::unique_ptr<VariableDeclarationNode> parseVariableDeclaration(bool consumeTerminator = true);
        std::unique_ptr<FunctionDeclarationNode> parseFunctionDeclaration();
        std::unique_ptr<ParameterListNode> parseParameterList();
        std::unique_ptr<ParameterNode> parseParameter();
        std::unique_ptr<AstNode> parseClassDeclaration();
        std::unique_ptr<FunctionDeclarationNode> parseClassMethod();
        std::unique_ptr<BlockStatementNode> parseBlock();
        std::unique_ptr<AstNode> parseStatement();
        std::unique_ptr<AstNode> parseIfStatement();
        std::unique_ptr<AstNode> parseForStatement();
        std::unique_ptr<AstNode> parseWhileStatement();
        std::unique_ptr<AstNode> parseReturnStatement();
        std::unique_ptr<AstNode> parseExpressionStatement();
        std::unique_ptr<AstNode> parseExpression();
        std::unique_ptr<AstNode> parseAssignment();
        std::unique_ptr<AstNode> parseConditional();
        std::unique_ptr<AstNode> parseBinaryExpression(std::unique_ptr<AstNode> (Parser::*nextLevel)(), const std::vector<std::string>& operators);
        std::unique_ptr<AstNode> parseLogicalOr();
        std::unique_ptr<AstNode> parseLogicalAnd();
        std::unique_ptr<AstNode> parseEquality();
        std::unique_ptr<AstNode> parseRelational();
        std::unique_ptr<AstNode> parseShift();
        std::unique_ptr<AstNode> parseAdditive();
        std::unique_ptr<AstNode> parseMultiplicative();
        std::unique_ptr<AstNode> parseUnary();
        std::unique_ptr<AstNode> parsePostfix();
        std::unique_ptr<AstNode> parsePrimary();
        std::unique_ptr<AstNode> parseArrayLiteral();
    };
}
