#include "../include/ast_node.h"

#include <utility>

namespace trans {

    AstNode::AstNode(AstNodeKind kind, std::string name, int line, int column)
        : kind_(kind), name_(std::move(name)), line_(line), column_(column) {}

    AstNodeKind AstNode::kind() const {
        return kind_;
    }

    const std::string& AstNode::name() const {
        return name_;
    }

    int AstNode::line() const {
        return line_;
    }

    int AstNode::column() const {
        return column_;
    }

    void AstNode::addChild(std::unique_ptr<AstNode> child) {
        children_.push_back(std::move(child));
    }

    const std::vector<std::unique_ptr<AstNode>>& AstNode::children() const {
        return children_;
    }

    std::string AstNode::label() const {
        return name_.empty() ? "Node" : name_;
    }

    DeclarationNode::DeclarationNode(AstNodeKind kind, std::string name, int line, int column)
        : AstNode(kind, std::move(name), line, column) {}

    StatementNode::StatementNode(AstNodeKind kind, std::string name, int line, int column)
        : AstNode(kind, std::move(name), line, column) {}

    ExpressionNode::ExpressionNode(AstNodeKind kind, std::string name, int line, int column)
        : AstNode(kind, std::move(name), line, column) {}

    ProgramNode::ProgramNode(int line, int column)
        : AstNode(AstNodeKind::Program, "Program", line, column) {}

    std::string ProgramNode::label() const {
        return "Program";
    }

    ParameterListNode::ParameterListNode(int line, int column)
        : AstNode(AstNodeKind::ParameterList, "Parameters", line, column) {}

    std::string ParameterListNode::label() const {
        return "Parameters";
    }

    ParameterNode::ParameterNode(std::string name, int line, int column)
        : DeclarationNode(AstNodeKind::Parameter, std::move(name), line, column) {}

    std::string ParameterNode::label() const {
        return "Parameter: " + name_;
    }

    VariableDeclarationNode::VariableDeclarationNode(std::string name, std::string keyword, int line, int column)
        : DeclarationNode(AstNodeKind::VariableDeclaration, std::move(name), line, column), keyword_(std::move(keyword)) {}

    const std::string& VariableDeclarationNode::keyword() const {
        return keyword_;
    }

    std::string VariableDeclarationNode::label() const {
        return "VariableDeclaration(" + keyword_ + "): " + name_;
    }

    FunctionDeclarationNode::FunctionDeclarationNode(std::string name, int line, int column)
        : DeclarationNode(AstNodeKind::FunctionDeclaration, std::move(name), line, column) {}

    std::string FunctionDeclarationNode::label() const {
        return "FunctionDeclaration: " + name_;
    }

    ClassDeclarationNode::ClassDeclarationNode(std::string name, int line, int column)
        : DeclarationNode(AstNodeKind::ClassDeclaration, std::move(name), line, column) {}

    std::string ClassDeclarationNode::label() const {
        return "ClassDeclaration: " + name_;
    }

    BlockStatementNode::BlockStatementNode(int line, int column)
        : StatementNode(AstNodeKind::BlockStatement, "Body", line, column) {}

    std::string BlockStatementNode::label() const {
        return "Body";
    }

    IfStatementNode::IfStatementNode(int line, int column)
        : StatementNode(AstNodeKind::IfStatement, "IfStatement", line, column) {}

    std::string IfStatementNode::label() const {
        return "IfStatement";
    }

    ForStatementNode::ForStatementNode(int line, int column)
        : StatementNode(AstNodeKind::ForStatement, "ForStatement", line, column) {}

    std::string ForStatementNode::label() const {
        return "ForStatement";
    }

    WhileStatementNode::WhileStatementNode(int line, int column)
        : StatementNode(AstNodeKind::WhileStatement, "WhileStatement", line, column) {}

    std::string WhileStatementNode::label() const {
        return "WhileStatement";
    }

    ReturnStatementNode::ReturnStatementNode(int line, int column)
        : StatementNode(AstNodeKind::ReturnStatement, "ReturnStatement", line, column) {}

    std::string ReturnStatementNode::label() const {
        return "ReturnStatement";
    }

    BreakStatementNode::BreakStatementNode(int line, int column)
        : StatementNode(AstNodeKind::BreakStatement, "BreakStatement", line, column) {}

    std::string BreakStatementNode::label() const {
        return "BreakStatement";
    }

    ContinueStatementNode::ContinueStatementNode(int line, int column)
        : StatementNode(AstNodeKind::ContinueStatement, "ContinueStatement", line, column) {}

    std::string ContinueStatementNode::label() const {
        return "ContinueStatement";
    }

    ExpressionStatementNode::ExpressionStatementNode(int line, int column)
        : StatementNode(AstNodeKind::ExpressionStatement, "ExpressionStatement", line, column) {}

    std::string ExpressionStatementNode::label() const {
        return "ExpressionStatement";
    }

    IdentifierExpressionNode::IdentifierExpressionNode(std::string identifier, int line, int column)
        : ExpressionNode(AstNodeKind::IdentifierExpression, std::move(identifier), line, column), identifier_(name_) {}

    std::string IdentifierExpressionNode::label() const {
        return "Identifier: " + identifier_;
    }

    LiteralExpressionNode::LiteralExpressionNode(std::string literal, int line, int column)
        : ExpressionNode(AstNodeKind::LiteralExpression, std::move(literal), line, column), literal_(name_) {}

    std::string LiteralExpressionNode::label() const {
        return "Literal: " + literal_;
    }

    BinaryExpressionNode::BinaryExpressionNode(std::string op, int line, int column)
        : ExpressionNode(AstNodeKind::BinaryExpression, std::move(op), line, column), op_(name_) {}

    std::string BinaryExpressionNode::label() const {
        return "BinaryExpression: " + op_;
    }

    UnaryExpressionNode::UnaryExpressionNode(std::string op, bool prefix, int line, int column)
        : ExpressionNode(AstNodeKind::UnaryExpression, std::move(op), line, column), op_(name_), prefix_(prefix) {}

    std::string UnaryExpressionNode::label() const {
        return std::string(prefix_ ? "UnaryPrefix: " : "UnaryPostfix: ") + op_;
    }

    CallExpressionNode::CallExpressionNode(int line, int column)
        : ExpressionNode(AstNodeKind::CallExpression, "CallExpression", line, column) {}

    std::string CallExpressionNode::label() const {
        return "CallExpression";
    }

    MemberExpressionNode::MemberExpressionNode(std::string accessor, std::string memberName, int line, int column)
        : ExpressionNode(AstNodeKind::MemberExpression, std::move(memberName), line, column), accessor_(std::move(accessor)), memberName_(name_) {}

    std::string MemberExpressionNode::label() const {
        return "MemberExpression: " + accessor_ + memberName_;
    }

    IndexExpressionNode::IndexExpressionNode(int line, int column)
        : ExpressionNode(AstNodeKind::IndexExpression, "IndexExpression", line, column) {}

    std::string IndexExpressionNode::label() const {
        return "IndexExpression";
    }

    ArrayExpressionNode::ArrayExpressionNode(int line, int column)
        : ExpressionNode(AstNodeKind::ArrayExpression, "ArrayExpression", line, column) {}

    std::string ArrayExpressionNode::label() const {
        return "ArrayExpression";
    }

    UnknownNode::UnknownNode(std::string message, int line, int column)
        : AstNode(AstNodeKind::Unknown, std::move(message), line, column), message_(name_) {}

    std::string UnknownNode::label() const {
        return "Unknown: " + message_;
    }
}
