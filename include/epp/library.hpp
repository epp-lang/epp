#pragma once

#include <functional>
#include <ostream>
#include <string>
#include <vector>

#include "ast.hpp"
#include "error.hpp"
#include "value.hpp"

struct Context {
    virtual ~Context() = default;
    virtual Value evaluate(const Expr& expr) = 0;
    virtual void set(const std::string& name, const Value& value) = 0;
    virtual std::ostream& output() = 0;
};

using Command = std::function<void(Context&, const CallStmt&)>;

struct Registry {
    virtual ~Registry() = default;
    virtual void add(const std::string& name, Command command) = 0;
};
