#pragma once

#include <string>

enum class TokenKind { Name, String, FString, Int, Symbol, Include, End };

struct Token {
    TokenKind kind;
    std::string text;
    int line;
};
