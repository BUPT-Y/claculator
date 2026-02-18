#ifndef CALCULATOR_H
#define CALCULATOR_H

#include "tokenizer.h"
#include "environment.h"
#include "history.h"
#include <memory>
#include <functional>
#include <map>
#include <iostream>
#include <complex>

class Calculator {
public:
    Calculator();
    bool processLine(const std::string& line, std::ostream& out = std::cout);

private:
    using Token = Tokenizer::Token;
    using Complex = std::complex<double>;

    std::unique_ptr<Tokenizer> tokenizer;
    Environment env;
    History history;
    Complex lastResult;  

    // Parsing functions (return complex)
    Complex parse_expression();
    Complex parse_term();
    Complex parse_factor();
    Complex parse_power();
    Complex parse_base();

    // Apply function to complex argument
    Complex apply_function(const std::string& name, const Complex& arg);

    // Format complex number according to current settings
    std::string format_complex(const Complex& z) const;

    // Function map
    using FuncPtr = std::function<Complex(const Complex&)>;
    std::map<std::string, FuncPtr> functions;

    bool seeded;  // for rand()
};

#endif