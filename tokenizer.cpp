#include "tokenizer.h"
#include <cctype>
#include <stdexcept>
#include <cstdlib>

Tokenizer::Tokenizer(const std::string& input) : input(input), pos(0) {
    next_char();
}

void Tokenizer::next_char() {
    current_char = (pos < input.length()) ? input[pos] : 0;
}

void Tokenizer::skip_whitespace() {
    while (pos < input.length() && std::isspace(input[pos])) {
        pos++;
    }
    next_char();
}

Tokenizer::Token Tokenizer::peek_token() {
    if (peeked.type != TOK_ERROR) return peeked;
    peeked = get_next_token_impl();
    return peeked;
}

Tokenizer::Token Tokenizer::get_next_token() {
    if (peeked.type != TOK_ERROR) {
        Token t = peeked;
        peeked.type = TOK_ERROR;
        return t;
    }
    return get_next_token_impl();
}

Tokenizer::Token Tokenizer::get_next_token_impl() {
    skip_whitespace();
    if (pos >= input.length()) {
        return Token(TOK_END);
    }

    char ch = current_char;
    if (std::isdigit(ch) || ch == '.') {
        return read_number();
    }
    else if (std::isalpha(ch) || ch == '_') {
        // Check for 'i' as imaginary unit (standalone)
        if (ch == 'i' && (pos + 1 >= input.length() || !std::isalnum(input[pos + 1]))) {
            pos++; next_char();
            return Token(TOK_IMAG_UNIT);
        }
        return read_identifier_or_function();
    }
    else if (ch == '(') {
        pos++; next_char(); return Token(TOK_LEFT_PAREN);
    }
    else if (ch == ')') {
        pos++; next_char(); return Token(TOK_RIGHT_PAREN);
    }
    else if (ch == '=') {
        pos++; next_char(); return Token(TOK_EQUAL, 0, "=");
    }
    else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^' || ch == '!' || ch == '<') {
        std::string op(1, ch);
        pos++; next_char(); return Token(TOK_OPERATOR, 0, op);
    }
    else {
        throw std::runtime_error(std::string("Unknown character: ") + ch);
    }
}

Tokenizer::Token Tokenizer::read_number() {
    size_t start = pos;
    if (current_char == '0' && pos + 1 < input.length()) {
        char next = input[pos + 1];
        if (next == 'x' || next == 'X') {
            pos += 2;
            start = pos;
            while (pos < input.length() && std::isxdigit(input[pos])) pos++;
            std::string num_str = input.substr(start, pos - start);
            next_char();
            char* endptr;
            long val = std::strtol(num_str.c_str(), &endptr, 16);
            if (*endptr != 0) throw std::runtime_error("Invalid hex number");
            return Token(TOK_NUMBER, static_cast<double>(val));
        }
        else if (next == 'b' || next == 'B') {
            pos += 2;
            start = pos;
            while (pos < input.length() && (input[pos] == '0' || input[pos] == '1')) pos++;
            std::string num_str = input.substr(start, pos - start);
            next_char();
            long val = 0;
            for (char c : num_str) {
                val = val * 2 + (c - '0');
            }
            return Token(TOK_NUMBER, static_cast<double>(val));
        }
    }
    while (pos < input.length() && (std::isdigit(input[pos]) || input[pos] == '.')) {
        pos++;
    }
    std::string num_str = input.substr(start, pos - start);
    next_char();
    return Token(TOK_NUMBER, std::stod(num_str));
}

Tokenizer::Token Tokenizer::read_identifier_or_function() {
    size_t start = pos;
    while (pos < input.length() && (std::isalnum(input[pos]) || input[pos] == '_')) {
        pos++;
    }
    std::string name = input.substr(start, pos - start);
    next_char();
    return Token(TOK_IDENTIFIER, 0, "", "", name);
}