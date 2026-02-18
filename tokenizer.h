#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <string>
#include <cstddef>

class Tokenizer {
public:
    enum TokenType {
        TOK_NUMBER,
        TOK_OPERATOR,
        TOK_FUNCTION,
        TOK_IDENTIFIER,
        TOK_IMAG_UNIT,      // 'i' as imaginary unit
        TOK_LEFT_PAREN,
        TOK_RIGHT_PAREN,
        TOK_EQUAL,
        TOK_END,
        TOK_ERROR
    };

    struct Token {
        TokenType type;
        double number;
        std::string op;
        std::string func;
        std::string ident;
        Token() : type(TOK_ERROR), number(0) {}
        Token(TokenType t, double n = 0, const std::string& o = "",
            const std::string& f = "", const std::string& i = "")
            : type(t), number(n), op(o), func(f), ident(i) {
        }
    };

    explicit Tokenizer(const std::string& input);
    Token peek_token();
    Token get_next_token();

private:
    std::string input;
    size_t pos;
    char current_char;
    Token peeked;

    void next_char();
    void skip_whitespace();
    Token get_next_token_impl();
    Token read_number();
    Token read_identifier_or_function();
};

#endif