#pragma once

#include <string>
#include <vector>

#include "epp/ast.hpp"
#include "token.hpp"

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);
    Program parse();

private:
    std::vector<Token> tokens;
    size_t position = 0;

    const Token& current() const;
    bool accept(const std::string& text);
    void expect(const std::string& text);
    std::string name();

    void usingNamespace();
    ClassBlock classBlock();
    CallStmt call();
    ExprPtr expression();
    ExprPtr fstring(const Token& token);
};
