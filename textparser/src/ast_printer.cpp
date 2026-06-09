#include "../include/ast_printer.h"

#include <ostream>
#include <string>

namespace {

    using trans::AstNode;
    using trans::AstNodeKind;

    std::string indentFor(std::size_t depth) {
        return std::string(depth * 4, ' ');
    }

    std::string compactExpressionText(const AstNode& node) {
        switch (node.kind()) {
        case AstNodeKind::IdentifierExpression:
        case AstNodeKind::LiteralExpression:
            return node.name();
        default:
            return {};
        }
    }

    std::string labelFor(const AstNode& node, const AstNode* parent, std::size_t childIndex) {
        if (node.kind() == AstNodeKind::ParameterList) {
            if (node.children().empty()) {
                return "Parameters: []";
            }
            return "Parameters";
        }

        if (node.kind() == AstNodeKind::BlockStatement) {
            return "Body";
        }

        if (node.kind() == AstNodeKind::BinaryExpression) {
            return "BinaryOp: " + node.name();
        }

        if (node.kind() == AstNodeKind::UnaryExpression) {
            return "UnaryOp: " + node.name();
        }

        if (node.kind() == AstNodeKind::CallExpression) {
            return "Call: " + node.name();
        }

        if (node.kind() == AstNodeKind::ArrayExpression) {
            return "ArrayExpression";
        }

        if (parent && parent->kind() == AstNodeKind::VariableDeclaration && childIndex == 0) {
            const std::string compact = compactExpressionText(node);
            if (!compact.empty()) {
                return "Initializer: " + compact;
            }
            return "Initializer";
        }

        if (parent && parent->kind() == AstNodeKind::ReturnStatement && childIndex == 0) {
            const std::string compact = compactExpressionText(node);
            if (!compact.empty()) {
                return "Expression: " + compact;
            }
            return "Expression";
        }

        if (node.kind() == AstNodeKind::ExpressionStatement) {
            return "ExpressionStatement";
        }

        return node.label();
    }

    void printNodeRecursive(const AstNode& node, std::ostream& output, std::size_t depth, const AstNode* parent, std::size_t childIndex, bool isLast) {
        const std::string prefix = indentFor(depth);
        if (depth == 0) {
            output << node.label() << '\n';
        } else {
            output << prefix << (isLast ? "`-- " : "|-- ") << labelFor(node, parent, childIndex) << '\n';
        }

        const auto& children = node.children();
        for (std::size_t index = 0; index < children.size(); ++index) {
            printNodeRecursive(*children[index], output, depth + 1, &node, index, index + 1 == children.size());
        }
    }
}

namespace trans {

    void AstPrinter::print(const AstNode& root, std::ostream& output) const {
        printNodeRecursive(root, output, 0, nullptr, 0, true);
    }

    void AstPrinter::printNode(const AstNode& node, std::ostream& output, const std::string& prefix, bool isLast) const {
        const std::size_t depth = prefix.size() / 4;
        printNodeRecursive(node, output, depth, nullptr, 0, isLast);
    }
}
