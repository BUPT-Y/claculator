#include "calculator.h"
#include <iostream>
#include <string>

void print_help() {
    std::cout << "Command-line calculator\n"
        << "Usage: calculator [OPTION]\n"
        << "If no option is given, enters interactive mode.\n\n"
        << "Options:\n"
        << "  -h          Show this help message\n"
        << "  -v          Show version information\n\n"
        << "Interactive commands:\n"
        << "  <expr>               Evaluate expression\n"
        << "  <var> = <expr>        Assign variable (real numbers only)\n"
        << "  history              Show history\n"
        << "  !n                   Replay history item n\n"
        << "  mode                 Show current angle mode\n"
        << "  mode rad             Set radians (default)\n"
        << "  mode deg             Set degrees\n"
        << "  base                 Show current output base\n"
        << "  base dec|hex|bin|oct Set output base for real numbers\n"
        << "  complex              Show complex mode status\n"
        << "  complex on           Enable complex mode\n"
        << "  complex off          Disable complex mode\n"
        << "  format               Show complex output format\n"
        << "  format rect          Set rectangular output (a+bi)\n"
        << "  format polar         Set polar output (r<theta)\n"
        << "  seed <n>             Set random seed\n"
        << "  pi, e                Built-in constants\n"
        << "  0xFF, 0b1010, 0777   Hexadecimal, binary, octal integers\n"
        << "In complex mode, input supports:\n"
        << "  a+bi                  Rectangular form\n"
        << "  r<theta               Polar form (theta unit depends on angle mode)\n"
        << "  i                      Imaginary unit\n"
        << "Supported functions:\n"
        << "  sin, cos, tan, asin, acos, atan,\n"
        << "  sinh, cosh, tanh, asinh, acosh, atanh,\n"
        << "  log, ln, log10, sqrt, abs, exp,\n"
        << "  floor, ceil, round, rand()\n";
}

void print_version() {
    std::cout << "command calculator version 1.0 (complex included)\n"
        << "Released: 2026-02-18\n"
        << "Author: DeepSeek & YangHuiJun\n"
        << "Built with passion and C++11.(^_^)\n";
}

int main(int argc, char* argv[]) {
    if (argc == 2) {
        std::string arg = argv[1];
        if (arg == "-h") {
            print_help();
            return 0;
        }
        else if (arg == "-v") {
            print_version();
            return 0;
        }
    }

    std::cout << "Enhanced Calculator with Complex Numbers (enter 'history' for past, 'mode' for angle, 'complex on' to enable complex mode)" << std::endl;
    std::string line;
    Calculator calc;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);
        if (line.empty()) break;
        try {
            calc.processLine(line, std::cout);
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }
    return 0;
}