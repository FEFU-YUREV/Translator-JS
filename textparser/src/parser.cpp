#include "../include/parser.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

namespace trans
{

    namespace
    {

        class ParserException final : public std::runtime_error
        {
        public:
            explicit ParserException(const std::string &message)
                : std::runtime_error(message) {}
        };

        bool isTriviaToken(const Token &token)
        {
            return token.type == TokenType::Comment;
        }

        bool isNumberToken(const Token &token)
        {
            return token.type == TokenType::Integer || token.type == TokenType::Float;
        }

    }

    Parser::Parser(std::vector<Token> tokens)
        : tokens_(std::move(tokens)), position_(0) {}

    const std::vector<ParseError> &Parser::diagnostics() const
    {
        return diagnostics_;
    }

    const Token &Parser::current() const
    {
        static const Token eofToken{TokenType::Unknown, "", -1, -1};
        if (position_ >= tokens_.size())
        {
            return eofToken;
        }
        return tokens_[position_];
    }

    const Token &Parser::previous() const
    {
        static const Token eofToken{TokenType::Unknown, "", -1, -1};
        if (position_ == 0 || position_ > tokens_.size())
        {
            return eofToken;
        }
        return tokens_[position_ - 1];
    }

    const Token &Parser::peek(std::size_t offset) const
    {
        static const Token eofToken{TokenType::Unknown, "", -1, -1};
        const std::size_t index = position_ + offset;
        if (index >= tokens_.size())
        {
            return eofToken;
        }
        return tokens_[index];
    }

    bool Parser::atEnd() const
    {
        return position_ >= tokens_.size();
    }

    bool Parser::check(TokenType type, const std::string &value) const
    {
        if (atEnd() || current().type != type)
        {
            return false;
        }
        return value.empty() || current().value == value;
    }

    bool Parser::checkValue(const std::string &value) const
    {
        return !atEnd() && current().value == value;
    }

    bool Parser::match(TokenType type, const std::string &value)
    {
        if (!check(type, value))
        {
            return false;
        }
        advance();
        return true;
    }

    bool Parser::matchValue(const std::string &value)
    {
        if (!checkValue(value))
        {
            return false;
        }
        advance();
        return true;
    }

    bool Parser::matchKeyword(const std::string &value)
    {
        return match(TokenType::Keyword, value);
    }

    const Token &Parser::advance()
    {
        if (!atEnd())
        {
            ++position_;
        }
        return previous();
    }

    const Token &Parser::consume(TokenType type, const std::string &value, const std::string &message)
    {
        if (check(type, value))
        {
            return advance();
        }
        reportError(message, current());
        raiseError(message);
    }

    const Token &Parser::consumeValue(const std::string &value, const std::string &message)
    {
        if (checkValue(value))
        {
            return advance();
        }
        reportError(message, current());
        raiseError(message);
    }

    void Parser::skipTrivia()
    {
        while (!atEnd() && isTriviaToken(current()))
        {
            advance();
        }
    }

    void Parser::synchronize()
    {
        if (atEnd())
        {
            return;
        }

        advance();

        while (!atEnd())
        {
            if (previous().value == ";" || previous().value == "}" || current().value == "}")
            {
                return;
            }
            advance();
        }
    }

    void Parser::reportError(const std::string &message, const Token &token)
    {
        diagnostics_.push_back({message, token.line, token.column});
    }

    [[noreturn]] void Parser::raiseError(const std::string &message) const
    {
        throw ParserException(message);
    }

    bool Parser::isVarKeyword() const
    {
        return check(TokenType::Keyword, "let") ||
               check(TokenType::Keyword, "const") ||
               check(TokenType::Keyword, "var");
    }

    bool Parser::isDeclarationStart() const
    {
        return isVarKeyword() ||
               check(TokenType::Keyword, "function") ||
               check(TokenType::Keyword, "class");
    }

    std::unique_ptr<AstNode> Parser::parseTopLevelItem()
    {
        skipTrivia();

        if (atEnd())
        {
            return nullptr;
        }

        if (check(TokenType::Keyword, "function"))
        {
            return parseFunctionDeclaration();
        }

        if (check(TokenType::Keyword, "class"))
        {
            return parseClassDeclaration();
        }

        if (isVarKeyword())
        {
            return parseVariableDeclaration(true);
        }

        return parseExpressionStatement();
    }

    std::unique_ptr<VariableDeclarationNode> Parser::parseVariableDeclaration(bool consumeTerminator)
    {
        const Token &kwToken = advance();
        const std::string keyword = kwToken.value;

        const Token &nameToken = consume(TokenType::Identifier, {}, "Expected variable name after '" + keyword + "'");
        auto node = std::make_unique<VariableDeclarationNode>(nameToken.value, keyword, nameToken.line, nameToken.column);

        if (matchValue("="))
        {
            node->addChild(parseExpression());
        }

        if (consumeTerminator)
        {
            consumeValue(";", "Expected ';' after variable declaration");
        }

        return node;
    }

    std::unique_ptr<FunctionDeclarationNode> Parser::parseFunctionDeclaration()
    {
        advance();
        const Token &nameToken = consume(TokenType::Identifier, {}, "Expected function name");
        auto node = std::make_unique<FunctionDeclarationNode>(nameToken.value, nameToken.line, nameToken.column);

        consumeValue("(", "Expected '(' after function name");
        node->addChild(parseParameterList());
        node->addChild(parseBlock());

        return node;
    }

    std::unique_ptr<ParameterListNode> Parser::parseParameterList()
    {
        auto parameters = std::make_unique<ParameterListNode>(current().line, current().column);

        if (checkValue(")"))
        {
            advance();
            return parameters;
        }

        std::size_t maxParameters = 100;
        std::size_t paramCount = 0;

        while (!atEnd() && paramCount < maxParameters)
        {
            parameters->addChild(parseParameter());
            paramCount++;
            if (matchValue(","))
            {
                continue;
            }
            consumeValue(")", "Expected ')' after parameter list");
            break;
        }

        return parameters;
    }

    std::unique_ptr<ParameterNode> Parser::parseParameter()
    {
        const Token &nameToken = consume(TokenType::Identifier, {}, "Expected parameter name");
        return std::make_unique<ParameterNode>(nameToken.value, nameToken.line, nameToken.column);
    }

    std::unique_ptr<AstNode> Parser::parseClassDeclaration()
    {
        advance();
        const Token &nameToken = consume(TokenType::Identifier, {}, "Expected class name");
        auto node = std::make_unique<ClassDeclarationNode>(nameToken.value, nameToken.line, nameToken.column);

        consumeValue("{", "Expected '{' after class name");

        std::size_t maxMembers = 1000;
        std::size_t memberCount = 0;

        while (!atEnd() && !checkValue("}") && memberCount < maxMembers)
        {
            skipTrivia();
            if (atEnd() || checkValue("}"))
            {
                break;
            }

            try
            {
                node->addChild(parseClassMethod());
                memberCount++;
            }
            catch (const ParserException &)
            {
                synchronize();
                memberCount++;
            }
        }

        consumeValue("}", "Expected '}' after class body");
        return node;
    }

    std::unique_ptr<FunctionDeclarationNode> Parser::parseClassMethod()
    {
        skipTrivia();

        if (check(TokenType::Keyword, "static"))
        {
            advance();
        }

        const Token &nameToken = current();
        std::string methodName;

        if (nameToken.type == TokenType::Identifier || nameToken.type == TokenType::Keyword)
        {
            methodName = nameToken.value;
            advance();
        }
        else
        {
            reportError("Expected method name", nameToken);
            raiseError("Expected method name");
        }

        auto node = std::make_unique<FunctionDeclarationNode>(methodName, nameToken.line, nameToken.column);

        consumeValue("(", "Expected '(' after method name");
        node->addChild(parseParameterList());
        node->addChild(parseBlock());

        return node;
    }

    std::unique_ptr<BlockStatementNode> Parser::parseBlock()
    {
        const Token &openBrace = consumeValue("{", "Expected '{' to start block");
        auto block = std::make_unique<BlockStatementNode>(openBrace.line, openBrace.column);

        std::size_t maxStatements = 1000;
        std::size_t statementCount = 0;

        while (!atEnd() && !checkValue("}") && statementCount < maxStatements)
        {
            skipTrivia();
            if (atEnd() || checkValue("}"))
            {
                break;
            }

            try
            {
                block->addChild(parseStatement());
                statementCount++;
            }
            catch (const ParserException &)
            {
                synchronize();
                statementCount++;
            }
        }

        consumeValue("}", "Expected '}' to close block");
        return block;
    }

    std::unique_ptr<AstNode> Parser::parseStatement()
    {
        skipTrivia();

        if (checkValue("{"))
        {
            return parseBlock();
        }

        if (check(TokenType::Keyword, "if"))
        {
            return parseIfStatement();
        }

        if (check(TokenType::Keyword, "for"))
        {
            return parseForStatement();
        }

        if (check(TokenType::Keyword, "while"))
        {
            return parseWhileStatement();
        }

        if (check(TokenType::Keyword, "return"))
        {
            return parseReturnStatement();
        }

        if (check(TokenType::Keyword, "break"))
        {
            const Token &token = advance();
            consumeValue(";", "Expected ';' after break");
            return std::make_unique<BreakStatementNode>(token.line, token.column);
        }

        if (check(TokenType::Keyword, "continue"))
        {
            const Token &token = advance();
            consumeValue(";", "Expected ';' after continue");
            return std::make_unique<ContinueStatementNode>(token.line, token.column);
        }

        if (check(TokenType::Keyword, "function"))
        {
            return parseFunctionDeclaration();
        }

        if (isVarKeyword())
        {
            return parseVariableDeclaration(true);
        }

        return parseExpressionStatement();
    }

    std::unique_ptr<AstNode> Parser::parseIfStatement()
    {
        const Token &ifToken = advance();
        consumeValue("(", "Expected '(' after if");
        auto node = std::make_unique<IfStatementNode>(ifToken.line, ifToken.column);
        node->addChild(parseExpression());
        consumeValue(")", "Expected ')' after if condition");
        node->addChild(parseStatement());
        if (matchKeyword("else"))
        {
            node->addChild(parseStatement());
        }
        return node;
    }

    std::unique_ptr<AstNode> Parser::parseForStatement()
    {
        const Token &forToken = advance();
        consumeValue("(", "Expected '(' after for");
        auto node = std::make_unique<ForStatementNode>(forToken.line, forToken.column);

        if (!checkValue(";"))
        {
            if (isVarKeyword())
            {
                node->addChild(parseVariableDeclaration(false));
            }
            else
            {
                node->addChild(parseExpression());
            }
        }
        consumeValue(";", "Expected ';' after for initializer");

        if (!checkValue(";"))
        {
            node->addChild(parseExpression());
        }
        consumeValue(";", "Expected ';' after for condition");

        if (!checkValue(")"))
        {
            node->addChild(parseExpression());
        }
        consumeValue(")", "Expected ')' after for clauses");
        node->addChild(parseStatement());
        return node;
    }

    std::unique_ptr<AstNode> Parser::parseWhileStatement()
    {
        const Token &whileToken = advance();
        consumeValue("(", "Expected '(' after while");
        auto node = std::make_unique<WhileStatementNode>(whileToken.line, whileToken.column);
        node->addChild(parseExpression());
        consumeValue(")", "Expected ')' after while condition");
        node->addChild(parseStatement());
        return node;
    }

    std::unique_ptr<AstNode> Parser::parseReturnStatement()
    {
        const Token &returnToken = advance();
        auto node = std::make_unique<ReturnStatementNode>(returnToken.line, returnToken.column);
        if (!checkValue(";"))
        {
            node->addChild(parseExpression());
        }
        consumeValue(";", "Expected ';' after return statement");
        return node;
    }

    std::unique_ptr<AstNode> Parser::parseExpressionStatement()
    {
        const Token &token = current();
        auto node = std::make_unique<ExpressionStatementNode>(token.line, token.column);
        node->addChild(parseExpression());
        consumeValue(";", "Expected ';' after expression");
        return node;
    }

    std::unique_ptr<AstNode> Parser::parseExpression()
    {
        return parseAssignment();
    }

    std::unique_ptr<AstNode> Parser::parseAssignment()
    {
        auto left = parseConditional();
        if (checkValue("=") || checkValue("+=") || checkValue("-=") ||
            checkValue("*=") || checkValue("/=") || checkValue("%="))
        {
            const Token &opToken = advance();
            auto node = std::make_unique<BinaryExpressionNode>(opToken.value, opToken.line, opToken.column);
            node->addChild(std::move(left));
            node->addChild(parseAssignment());
            return node;
        }
        return left;
    }

    std::unique_ptr<AstNode> Parser::parseConditional()
    {
        auto condition = parseLogicalOr();
        if (matchValue("?"))
        {
            const Token &questionToken = previous();
            auto node = std::make_unique<BinaryExpressionNode>("?:", questionToken.line, questionToken.column);
            node->addChild(std::move(condition));
            node->addChild(parseExpression());
            consumeValue(":", "Expected ':' in conditional expression");
            node->addChild(parseExpression());
            return node;
        }
        return condition;
    }

    std::unique_ptr<AstNode> Parser::parseBinaryExpression(std::unique_ptr<AstNode> (Parser::*nextLevel)(), const std::vector<std::string> &operators)
    {
        auto left = (this->*nextLevel)();
        while (!atEnd())
        {
            if (std::find(operators.begin(), operators.end(), current().value) == operators.end())
            {
                break;
            }
            const Token &opToken = advance();
            auto node = std::make_unique<BinaryExpressionNode>(opToken.value, opToken.line, opToken.column);
            node->addChild(std::move(left));
            node->addChild((this->*nextLevel)());
            left = std::move(node);
        }
        return left;
    }

    std::unique_ptr<AstNode> Parser::parseLogicalOr()
    {
        return parseBinaryExpression(&Parser::parseLogicalAnd, {"||"});
    }

    std::unique_ptr<AstNode> Parser::parseLogicalAnd()
    {
        return parseBinaryExpression(&Parser::parseEquality, {"&&"});
    }

    std::unique_ptr<AstNode> Parser::parseEquality()
    {
        return parseBinaryExpression(&Parser::parseRelational, {"===", "!==", "==", "!="});
    }

    std::unique_ptr<AstNode> Parser::parseRelational()
    {
        return parseBinaryExpression(&Parser::parseShift, {"<", ">", "<=", ">="});
    }

    std::unique_ptr<AstNode> Parser::parseShift()
    {
        return parseBinaryExpression(&Parser::parseAdditive, {"<<", ">>"});
    }

    std::unique_ptr<AstNode> Parser::parseAdditive()
    {
        return parseBinaryExpression(&Parser::parseMultiplicative, {"+", "-"});
    }

    std::unique_ptr<AstNode> Parser::parseMultiplicative()
    {
        return parseBinaryExpression(&Parser::parseUnary, {"*", "/", "%"});
    }

    std::unique_ptr<AstNode> Parser::parseUnary()
    {
        if (checkValue("!") || checkValue("-") || checkValue("+") ||
            checkValue("++") || checkValue("--") ||
            check(TokenType::Keyword, "typeof") ||
            check(TokenType::Keyword, "new") ||
            check(TokenType::Keyword, "delete") ||
            check(TokenType::Keyword, "void"))
        {
            const Token &opToken = advance();
            auto node = std::make_unique<UnaryExpressionNode>(opToken.value, true, opToken.line, opToken.column);
            node->addChild(parseUnary());
            return node;
        }
        return parsePostfix();
    }

    std::unique_ptr<AstNode> Parser::parsePostfix()
    {
        auto node = parsePrimary();

        while (!atEnd())
        {
            if (checkValue("("))
            {
                const Token &callToken = advance();
                auto callNode = std::make_unique<CallExpressionNode>(callToken.line, callToken.column);
                callNode->addChild(std::move(node));
                if (!checkValue(")"))
                {
                    while (true)
                    {
                        callNode->addChild(parseExpression());
                        if (!matchValue(","))
                        {
                            break;
                        }
                    }
                }
                consumeValue(")", "Expected ')' after function call arguments");
                node = std::move(callNode);
                continue;
            }

            if (checkValue("["))
            {
                const Token &indexToken = advance();
                auto indexNode = std::make_unique<IndexExpressionNode>(indexToken.line, indexToken.column);
                indexNode->addChild(std::move(node));
                if (!checkValue("]"))
                {
                    indexNode->addChild(parseExpression());
                }
                consumeValue("]", "Expected ']' after index expression");
                node = std::move(indexNode);
                continue;
            }

            if (checkValue("."))
            {
                const Token &accessorToken = advance();
                const Token &memberToken = consume(TokenType::Identifier, {}, "Expected member name after '.'");
                auto memberNode = std::make_unique<MemberExpressionNode>(accessorToken.value, memberToken.value, accessorToken.line, accessorToken.column);
                memberNode->addChild(std::move(node));
                node = std::move(memberNode);
                continue;
            }

            if (checkValue("++") || checkValue("--"))
            {
                const Token &opToken = advance();
                auto unaryNode = std::make_unique<UnaryExpressionNode>(opToken.value, false, opToken.line, opToken.column);
                unaryNode->addChild(std::move(node));
                node = std::move(unaryNode);
                continue;
            }

            break;
        }

        return node;
    }

    std::unique_ptr<AstNode> Parser::parsePrimary()
    {
        skipTrivia();

        if (atEnd())
        {
            reportError("Unexpected end of input in expression", previous());
            raiseError("Unexpected end of input in expression");
        }

        const Token &token = current();

        if (isNumberToken(token) || token.type == TokenType::StringLiteral || token.type == TokenType::CharLiteral)
        {
            advance();
            return std::make_unique<LiteralExpressionNode>(token.value, token.line, token.column);
        }

        if (token.type == TokenType::Identifier ||
            (token.type == TokenType::Keyword &&
             (token.value == "true" || token.value == "false" ||
              token.value == "null" || token.value == "undefined" ||
              token.value == "this")))
        {
            advance();
            return std::make_unique<IdentifierExpressionNode>(token.value, token.line, token.column);
        }

        if (checkValue("("))
        {
            advance();
            auto expression = parseExpression();
            consumeValue(")", "Expected ')' after expression");
            return expression;
        }

        if (checkValue("["))
        {
            return parseArrayLiteral();
        }

        reportError("Expected expression", token);
        raiseError("Expected expression");
    }

    std::unique_ptr<AstNode> Parser::parseArrayLiteral()
    {
        const Token &openBracket = consumeValue("[", "Expected '[' to start array literal");
        auto list = std::make_unique<ArrayExpressionNode>(openBracket.line, openBracket.column);

        if (!checkValue("]"))
        {
            std::size_t maxElements = 1000;
            std::size_t elementCount = 0;
            while (elementCount < maxElements)
            {
                list->addChild(parseExpression());
                elementCount++;
                if (!matchValue(","))
                {
                    break;
                }
            }
        }

        consumeValue("]", "Expected ']' to close array literal");
        return list;
    }

    std::unique_ptr<ProgramNode> Parser::parseProgram()
    {
        auto program = std::make_unique<ProgramNode>();

        std::size_t maxTopLevelItems = 1000;
        std::size_t itemCount = 0;

        while (!atEnd() && itemCount < maxTopLevelItems)
        {
            skipTrivia();
            if (atEnd())
            {
                break;
            }

            try
            {
                auto item = parseTopLevelItem();
                if (item)
                {
                    program->addChild(std::move(item));
                    itemCount++;
                }
            }
            catch (const ParserException &)
            {
                synchronize();
                itemCount++;
            }
        }

        return program;
    }
}
