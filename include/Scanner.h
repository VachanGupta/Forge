#ifndef SCANNER_H
#define SCANNER_H

#include <string>
#include <vector>
#include <map>
#include <any>       
#include "Token.h"  

class Scanner {
public:
    bool hadError = false;

private:
    const std::string source;
    std::vector<Token> tokens;
    
    int start = 0;
    int current = 0;
    int line = 1;

    std::map<std::string, TokenType> keywords;

    bool isAtEnd();
    void scanToken();
    char advance();
    void addToken(TokenType type);
    void addToken(TokenType type, std::any literal);
    bool match(char expected);
    char peek();
    char peekNext(); 
    
    void scanString();      
    void scanNumber();      
    void scanIdentifier();  

public:
    Scanner(std::string source);
    std::vector<Token> scanTokens();
};

#endif