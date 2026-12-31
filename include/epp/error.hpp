#pragma once

#include <stdexcept>
#include <string>

struct EppError : std::runtime_error {
    EppError(int line, const std::string& message)
        : std::runtime_error("line " + std::to_string(line) + ": " + message) {}
};
