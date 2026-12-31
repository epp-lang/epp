#pragma once

#include <map>
#include <ostream>
#include <string>

#include "epp/library.hpp"

class Interpreter : private ExprVisitor, public Context, public Registry {
public:
    explicit Interpreter(std::ostream& stream);
    void run(const Program& program);

    Value evaluate(const Expr& expr) override;
    void set(const std::string& name, const Value& value) override;
    std::ostream& output() override;
    void add(const std::string& name, Command command) override;

private:
    std::ostream& stream;
    std::map<std::string, Value> variables;
    std::map<std::string, Command> commands;
    Value result{Type::String, ""};

    void visit(const LiteralExpr& expr) override;
    void visit(const VariableExpr& expr) override;
    void visit(const FStringExpr& expr) override;
};
