#pragma once

#include <string>
#include <vector>

#include "token.hpp"

class Lexer {
public:
    explicit Lexer(std::string source);
    std::vector<Token> tokenize();

private:
    std::string source;
    size_t position = 0;
    int line = 1;
    std::vector<Token> tokens;

    char peek(size_t offset = 0) const;
    void add(TokenKind kind, std::string text);
    void include();
    std::string string();
    void number();
    void name();
};
