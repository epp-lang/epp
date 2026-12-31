#include "parser.hpp"

#include <cctype>
#include <utility>

#include "epp/error.hpp"

namespace {

bool isName(const std::string& text) {
    if (text.empty() || std::isdigit(static_cast<unsigned char>(text[0]))) return false;
    for (char c : text)
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_') return false;
    return true;
}

}

Parser::Parser(std::vector<Token> tokens) : tokens(std::move(tokens)) {}

const Token& Parser::current() const { return tokens[position]; }

bool Parser::accept(const std::string& text) {
    const Token& token = current();
    bool matches = (token.kind == TokenKind::Name || token.kind == TokenKind::Symbol) && token.text == text;
    if (matches) ++position;
    return matches;
}

void Parser::expect(const std::string& text) {
    if (!accept(text)) throw EppError(current().line, "expected " + text + ", got " + current().text);
}

std::string Parser::name() {
    if (current().kind != TokenKind::Name) throw EppError(current().line, "expected a name, got " + current().text);
    return tokens[position++].text;
}

Program Parser::parse() {
    Program program;
    while (current().kind == TokenKind::Include) program.includes.push_back(tokens[position++].text);
    while (accept("using")) usingNamespace();
    while (current().kind != TokenKind::End) program.classes.push_back(classBlock());
    return program;
}

void Parser::usingNamespace() {
    expect("namespace");
    name();
    while (accept("::")) name();
}

ClassBlock Parser::classBlock() {
    expect("class");
    expect(".");
    expect("create");
    expect("(");
    if (current().kind != TokenKind::String) throw EppError(current().line, "class name must be a string");
    ClassBlock block;
    block.name = tokens[position++].text;
    expect(")");
    expect("{");
    while (!accept("}")) block.body.push_back(call());
    return block;
}

CallStmt Parser::call() {
    CallStmt statement;
    statement.line = current().line;
    statement.name = name();
    while (accept(".")) statement.name += "." + name();
    expect("(");
    if (!accept(")")) {
        do statement.arguments.push_back(expression());
        while (accept(","));
        expect(")");
    }
    return statement;
}

ExprPtr Parser::expression() {
    const Token& token = current();
    ExprPtr result;
    switch (token.kind) {
        case TokenKind::String:
            result = std::make_unique<LiteralExpr>(token.line, Type::String, token.text);
            break;
        case TokenKind::Int:
            result = std::make_unique<LiteralExpr>(token.line, Type::Int, token.text);
            break;
        case TokenKind::Name:
            result = std::make_unique<VariableExpr>(token.line, token.text);
            break;
        case TokenKind::FString:
            result = fstring(token);
            break;
        default:
            throw EppError(token.line, "expected a value, got " + token.text);
    }
    ++position;
    return result;
}

ExprPtr Parser::fstring(const Token& token) {
    const std::string& text = token.text;
    std::vector<ExprPtr> parts;
    std::string literal;
    auto flush = [&] {
        if (literal.empty()) return;
        parts.push_back(std::make_unique<LiteralExpr>(token.line, Type::String, literal));
        literal.clear();
    };
    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if ((c == '{' || c == '}') && i + 1 < text.size() && text[i + 1] == c) {
            literal += c;
            ++i;
        } else if (c == '{') {
            size_t end = text.find('}', i);
            if (end == std::string::npos) throw EppError(token.line, "missing } in f-string");
            std::string variable = text.substr(i + 1, end - i - 1);
            if (!isName(variable)) throw EppError(token.line, "expected a variable name inside { }");
            flush();
            parts.push_back(std::make_unique<VariableExpr>(token.line, variable));
            i = end;
        } else if (c == '}') {
            throw EppError(token.line, "single } in f-string");
        } else {
            literal += c;
        }
    }
    flush();
    return std::make_unique<FStringExpr>(token.line, std::move(parts));
}
