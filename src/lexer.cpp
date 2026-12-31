#include "lexer.hpp"

#include <cctype>
#include <utility>

#include "epp/error.hpp"

namespace {

bool isDigit(char c) { return std::isdigit(static_cast<unsigned char>(c)); }
bool isStart(char c) { return std::isalpha(static_cast<unsigned char>(c)) || c == '_'; }
bool isSpace(char c) { return std::isspace(static_cast<unsigned char>(c)); }

}

Lexer::Lexer(std::string source) : source(std::move(source)) {}

char Lexer::peek(size_t offset) const {
    return position + offset < source.size() ? source[position + offset] : '\0';
}

void Lexer::add(TokenKind kind, std::string text) {
    tokens.push_back({kind, std::move(text), line});
}

std::vector<Token> Lexer::tokenize() {
    while (position < source.size()) {
        char c = peek();
        if (c == '\n') {
            ++line;
            ++position;
        } else if (isSpace(c)) {
            ++position;
        } else if (source.compare(position, 8, "#include") == 0) {
            include();
        } else if (c == 'f' && peek(1) == '"') {
            ++position;
            add(TokenKind::FString, string());
        } else if (c == '"') {
            add(TokenKind::String, string());
        } else if (isDigit(c) || (c == '-' && isDigit(peek(1)))) {
            number();
        } else if (isStart(c)) {
            name();
        } else if (c == ':' && peek(1) == ':') {
            add(TokenKind::Symbol, "::");
            position += 2;
        } else if (std::string(".(){},").find(c) != std::string::npos) {
            add(TokenKind::Symbol, std::string(1, c));
            ++position;
        } else {
            throw EppError(line, std::string("unexpected character ") + c);
        }
    }
    add(TokenKind::End, "end of file");
    return tokens;
}

void Lexer::include() {
    size_t end = source.find('\n', position);
    if (end == std::string::npos) end = source.size();
    std::string rest = source.substr(position + 8, end - position - 8);
    size_t open = rest.find_first_not_of(" \t\r");
    size_t close = rest.find_last_not_of(" \t\r");
    std::string suffix = ".epp>";
    if (open == std::string::npos || rest[open] != '<' || close < open + suffix.size() + 1 ||
        rest.compare(close + 1 - suffix.size(), suffix.size(), suffix) != 0)
        throw EppError(line, "expected #include <name.epp>");
    std::string library = rest.substr(open + 1, close - open - suffix.size());
    for (char c : library)
        if (!isStart(c) && !isDigit(c)) throw EppError(line, "bad library name " + library);
    add(TokenKind::Include, library);
    position = end;
}

std::string Lexer::string() {
    std::string result;
    for (++position; position < source.size() && peek() != '\n'; ++position) {
        char c = peek();
        if (c == '"') {
            ++position;
            return result;
        }
        if (c != '\\') {
            result += c;
            continue;
        }
        ++position;
        char next = peek();
        if (next == 'n') result += '\n';
        else if (next == 't') result += '\t';
        else if (next == '"' || next == '\\') result += next;
        else throw EppError(line, "unknown escape in string");
    }
    throw EppError(line, "missing closing quote");
}

void Lexer::number() {
    size_t start = position++;
    while (isDigit(peek())) ++position;
    add(TokenKind::Int, source.substr(start, position - start));
}

void Lexer::name() {
    size_t start = position;
    while (isStart(peek()) || isDigit(peek())) ++position;
    add(TokenKind::Name, source.substr(start, position - start));
}
