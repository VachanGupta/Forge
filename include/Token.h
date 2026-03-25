#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <iostream>
#include <any> 
#include "TokenType.h"

class Token {
public:
    const TokenType type;
    const std::string lexeme;
    const std::any literal;
    const int line;

    Token(TokenType type, std::string lexeme, std::any literal, int line)
        : type(type), lexeme(lexeme), literal(literal), line(line) {}

    std::string toString() const {
        return std::to_string(type) + " " + lexeme;
    }
};

#endif