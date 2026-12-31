#include "interpreter.hpp"

#include <utility>

Interpreter::Interpreter(std::ostream& stream) : stream(stream) {}

void Interpreter::run(const Program& program) {
    for (const ClassBlock& block : program.classes) {
        variables.clear();
        for (const CallStmt& call : block.body) {
            auto found = commands.find(call.name);
            if (found == commands.end())
                throw EppError(call.line, "unknown command " + call.name + " (missing #include?)");
            found->second(*this, call);
        }
    }
}

Value Interpreter::evaluate(const Expr& expr) {
    expr.accept(*this);
    return result;
}

void Interpreter::set(const std::string& name, const Value& value) {
    variables.insert_or_assign(name, value);
}

std::ostream& Interpreter::output() { return stream; }

void Interpreter::add(const std::string& name, Command command) {
    commands.insert_or_assign(name, std::move(command));
}

void Interpreter::visit(const LiteralExpr& expr) {
    result = {expr.type, expr.text};
}

void Interpreter::visit(const VariableExpr& expr) {
    auto found = variables.find(expr.name);
    if (found == variables.end()) throw EppError(expr.line, "unknown variable " + expr.name);
    result = found->second;
}

void Interpreter::visit(const FStringExpr& expr) {
    std::string text;
    for (const ExprPtr& part : expr.parts) text += evaluate(*part).text;
    result = {Type::String, text};
}
