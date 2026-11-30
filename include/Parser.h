#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <memory>
#include "Token.h"
#include "Expr.h"
#include "Stmt.h"

class Parser {
private:
    const std::vector<Token> tokens;
    int current = 0;

    std::shared_ptr<Stmt> declaration();
    std::shared_ptr<Stmt> varDeclaration();
    std::shared_ptr<Stmt> function(std::string kind); 
    std::shared_ptr<Stmt> statement();
    std::shared_ptr<Stmt> ifStatement();
    std::shared_ptr<Stmt> whileStatement();
    std::shared_ptr<Stmt> forStatement();
    std::vector<std::shared_ptr<Stmt>> block();
    std::shared_ptr<Stmt> printStatement();
    std::shared_ptr<Stmt> returnStatement(); 
    std::shared_ptr<Stmt> expressionStatement();

    std::shared_ptr<Expr> expression();
    std::shared_ptr<Expr> assignment();
    std::shared_ptr<Expr> equality();
    std::shared_ptr<Expr> comparison();
    std::shared_ptr<Expr> term();
    std::shared_ptr<Expr> factor();
    std::shared_ptr<Expr> unary();
    std::shared_ptr<Expr> call(); 
    std::shared_ptr<Expr> finishCall(std::shared_ptr<Expr> callee);
    std::shared_ptr<Expr> primary();

    bool match(const std::vector<TokenType>& types);
    bool check(TokenType type);
    bool isAtEnd();
    Token advance();
    Token peek();
    Token previous();
    Token consume(TokenType type, std::string message);
    void error(Token token, std::string message);
    void synchronize();

public:
    bool hadError = false;
    Parser(std::vector<Token> tokens);
    std::vector<std::shared_ptr<Stmt>> parse(); 
};

#endif