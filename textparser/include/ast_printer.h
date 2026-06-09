#pragma once

#include <iosfwd>

#include "ast_node.h"

namespace trans {

    class AstPrinter {
    public:
        void print(const AstNode& root, std::ostream& output) const;

    private:
        void printNode(const AstNode& node, std::ostream& output, const std::string& prefix, bool isLast) const;
    };
}
