#pragma once

#include <memory>
#include <string>
#include <vector>

namespace trans {

    enum class AstNodeKind {
        Program,
        ParameterList,
        Parameter,
        VariableDeclaration,
        FunctionDeclaration,
        ClassDeclaration,
        BlockStatement,
        IfStatement,
        ForStatement,
        WhileStatement,
        ReturnStatement,
        BreakStatement,
        ContinueStatement,
        ExpressionStatement,
        IdentifierExpression,
        LiteralExpression,
        BinaryExpression,
        UnaryExpression,
        CallExpression,
        MemberExpression,
        IndexExpression,
        ArrayExpression,
        Unknown
    };

    class AstNode {
    public:
        AstNode(AstNodeKind kind, std::string name = {}, int line = 0, int column = 0);
        virtual ~AstNode() = default;

        AstNodeKind kind() const;
        const std::string& name() const;
        int line() const;
        int column() const;

        void addChild(std::unique_ptr<AstNode> child);
        const std::vector<std::unique_ptr<AstNode>>& children() const;

        virtual std::string label() const;

    protected:
        AstNodeKind kind_;
        std::string name_;
        int line_;
        int column_;
        std::vector<std::unique_ptr<AstNode>> children_;
    };

    class DeclarationNode : public AstNode {
    protected:
        DeclarationNode(AstNodeKind kind, std::string name = {}, int line = 0, int column = 0);
    };

    class StatementNode : public AstNode {
    protected:
        StatementNode(AstNodeKind kind, std::string name = {}, int line = 0, int column = 0);
    };

    class ExpressionNode : public AstNode {
    protected:
        ExpressionNode(AstNodeKind kind, std::string name = {}, int line = 0, int column = 0);
    };

    class ProgramNode final : public AstNode {
    public:
        ProgramNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class ParameterListNode final : public AstNode {
    public:
        ParameterListNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class ParameterNode final : public DeclarationNode {
    public:
        ParameterNode(std::string name, int line = 0, int column = 0);
        std::string label() const override;
    };

    class VariableDeclarationNode final : public DeclarationNode {
    public:
        VariableDeclarationNode(std::string name, std::string keyword, int line = 0, int column = 0);
        const std::string& keyword() const;
        std::string label() const override;

    private:
        std::string keyword_;
    };

    class FunctionDeclarationNode final : public DeclarationNode {
    public:
        FunctionDeclarationNode(std::string name, int line = 0, int column = 0);
        std::string label() const override;
    };

    class ClassDeclarationNode final : public DeclarationNode {
    public:
        ClassDeclarationNode(std::string name, int line = 0, int column = 0);
        std::string label() const override;
    };

    class BlockStatementNode final : public StatementNode {
    public:
        BlockStatementNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class IfStatementNode final : public StatementNode {
    public:
        IfStatementNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class ForStatementNode final : public StatementNode {
    public:
        ForStatementNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class WhileStatementNode final : public StatementNode {
    public:
        WhileStatementNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class ReturnStatementNode final : public StatementNode {
    public:
        ReturnStatementNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class BreakStatementNode final : public StatementNode {
    public:
        BreakStatementNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class ContinueStatementNode final : public StatementNode {
    public:
        ContinueStatementNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class ExpressionStatementNode final : public StatementNode {
    public:
        ExpressionStatementNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class IdentifierExpressionNode final : public ExpressionNode {
    public:
        IdentifierExpressionNode(std::string identifier, int line = 0, int column = 0);
        std::string label() const override;

    private:
        std::string identifier_;
    };

    class LiteralExpressionNode final : public ExpressionNode {
    public:
        LiteralExpressionNode(std::string literal, int line = 0, int column = 0);
        std::string label() const override;

    private:
        std::string literal_;
    };

    class BinaryExpressionNode final : public ExpressionNode {
    public:
        BinaryExpressionNode(std::string op, int line = 0, int column = 0);
        std::string label() const override;

    private:
        std::string op_;
    };

    class UnaryExpressionNode final : public ExpressionNode {
    public:
        UnaryExpressionNode(std::string op, bool prefix, int line = 0, int column = 0);
        std::string label() const override;

    private:
        std::string op_;
        bool prefix_;
    };

    class CallExpressionNode final : public ExpressionNode {
    public:
        CallExpressionNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class MemberExpressionNode final : public ExpressionNode {
    public:
        MemberExpressionNode(std::string accessor, std::string memberName, int line = 0, int column = 0);
        std::string label() const override;

    private:
        std::string accessor_;
        std::string memberName_;
    };

    class IndexExpressionNode final : public ExpressionNode {
    public:
        IndexExpressionNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class ArrayExpressionNode final : public ExpressionNode {
    public:
        ArrayExpressionNode(int line = 0, int column = 0);
        std::string label() const override;
    };

    class UnknownNode final : public AstNode {
    public:
        UnknownNode(std::string message, int line = 0, int column = 0);
        std::string label() const override;

    private:
        std::string message_;
    };
}
