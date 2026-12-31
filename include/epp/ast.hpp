#pragma once

#include <memory>
#include <string>
#include <vector>

enum class Type { String, Int };

struct LiteralExpr;
struct VariableExpr;
struct FStringExpr;

struct ExprVisitor {
    virtual ~ExprVisitor() = default;
    virtual void visit(const LiteralExpr& expr) = 0;
    virtual void visit(const VariableExpr& expr) = 0;
    virtual void visit(const FStringExpr& expr) = 0;
};

struct Expr {
    int line;
    explicit Expr(int line) : line(line) {}
    virtual ~Expr() = default;
    virtual void accept(ExprVisitor& visitor) const = 0;
};

using ExprPtr = std::unique_ptr<Expr>;

struct LiteralExpr : Expr {
    Type type;
    std::string text;
    LiteralExpr(int line, Type type, std::string text) : Expr(line), type(type), text(std::move(text)) {}
    void accept(ExprVisitor& visitor) const override { visitor.visit(*this); }
};

struct VariableExpr : Expr {
    std::string name;
    VariableExpr(int line, std::string name) : Expr(line), name(std::move(name)) {}
    void accept(ExprVisitor& visitor) const override { visitor.visit(*this); }
};

struct FStringExpr : Expr {
    std::vector<ExprPtr> parts;
    FStringExpr(int line, std::vector<ExprPtr> parts) : Expr(line), parts(std::move(parts)) {}
    void accept(ExprVisitor& visitor) const override { visitor.visit(*this); }
};

struct CallStmt {
    int line;
    std::string name;
    std::vector<ExprPtr> arguments;
};

struct ClassBlock {
    std::string name;
    std::vector<CallStmt> body;
};

struct Program {
    std::vector<std::string> includes;
    std::vector<ClassBlock> classes;
};
