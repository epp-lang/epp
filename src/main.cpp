#include <fstream>
#include <iostream>
#include <sstream>

#include "interpreter.hpp"
#include "lexer.hpp"
#include "loader.hpp"
#include "parser.hpp"

int main(int argc, char* argv[]) {
    try {
        std::ostringstream source;
        if (argc > 1) {
            std::ifstream file(argv[1]);
            if (!file) throw std::runtime_error(std::string("cannot open ") + argv[1]);
            source << file.rdbuf();
        } else {
            source << std::cin.rdbuf();
        }
        Program program = Parser(Lexer(source.str()).tokenize()).parse();
        Interpreter interpreter(std::cout);
        for (const std::string& library : program.includes) loadLibrary(library, interpreter);
        interpreter.run(program);
    } catch (const std::exception& error) {
        std::cerr << "E++ error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
