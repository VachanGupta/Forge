#include "../include/Parser.h"
#include <iostream>

using namespace std;

Parser::Parser(vector<Token> tokens) : tokens(tokens) {}

vector<shared_ptr<Stmt>> Parser::parse() {
    vector<shared_ptr<Stmt>> statements;
    while (!isAtEnd()) {
        shared_ptr<Stmt> decl = declaration();
        if (decl != nullptr) {
            statements.push_back(decl);
        }
    }
    return statements;
}

shared_ptr<Stmt> Parser::declaration() {
    try {
        if (match({FUN})) return function("function");
        if (match({VAR})) return varDeclaration();
        return statement();
    } catch (runtime_error& error) {
        synchronize();
        return nullptr;
    }
}

shared_ptr<Stmt> Parser::function(string kind) {
    Token name = consume(IDENTIFIER, "Expect " + kind + " name.");
    consume(LEFT_PAREN, "Expect '(' after " + kind + " name.");
    vector<Token> parameters;
    if (!check(RIGHT_PAREN)) {
        do {
            if (parameters.size() >= 255) {
                error(peek(), "Can't have more than 255 parameters.");
            }
            parameters.push_back(consume(IDENTIFIER, "Expect parameter name."));
        } while (match({COMMA}));
    }
    consume(RIGHT_PAREN, "Expect ')' after parameters.");
    consume(LEFT_BRACE, "Expect '{' before " + kind + " body.");
    vector<shared_ptr<Stmt>> body = block();
    return make_shared<Function>(name, parameters, body);
}

shared_ptr<Stmt> Parser::varDeclaration() {
    Token name = consume(IDENTIFIER, "Expect variable name.");
    shared_ptr<Expr> initializer = nullptr;
    if (match({EQUAL})) {
        initializer = expression();
    }
    consume(SEMICOLON, "Expect ';' after variable declaration.");
    return make_shared<VarStmt>(name, initializer);
}

shared_ptr<Stmt> Parser::statement() {
    if (match({FOR})) return forStatement();
    if (match({IF})) return ifStatement();
    if (match({WHILE})) return whileStatement();
    if (match({RETURN})) return returnStatement(); 
    if (match({LEFT_BRACE})) return make_shared<Block>(block());
    if (match({PRINT})) return printStatement();
    return expressionStatement();
}

shared_ptr<Stmt> Parser::returnStatement() {
    Token keyword = previous();
    shared_ptr<Expr> value = nullptr;
    if (!check(SEMICOLON)) {
        value = expression();
    }
    consume(SEMICOLON, "Expect ';' after return value.");
    return make_shared<Return>(keyword, value);
}

shared_ptr<Stmt> Parser::ifStatement() {
    consume(LEFT_PAREN, "Expect '(' after 'if'.");
    shared_ptr<Expr> condition = expression();
    consume(RIGHT_PAREN, "Expect ')' after if condition.");
    shared_ptr<Stmt> thenBranch = statement();
    shared_ptr<Stmt> elseBranch = nullptr;
    if (match({ELSE})) {
        elseBranch = statement();
    }
    return make_shared<IfStmt>(condition, thenBranch, elseBranch);
}

shared_ptr<Stmt> Parser::whileStatement() {
    consume(LEFT_PAREN, "Expect '(' after 'while'.");
    shared_ptr<Expr> condition = expression();
    consume(RIGHT_PAREN, "Expect ')' after condition.");
    shared_ptr<Stmt> body = statement();
    return make_shared<WhileStmt>(condition, body);
}

// for (init; cond; incr) body  is desugared to
// { init; while (cond) { body; incr; } }
shared_ptr<Stmt> Parser::forStatement() {
    consume(LEFT_PAREN, "Expect '(' after 'for'.");

    shared_ptr<Stmt> initializer;
    if (match({SEMICOLON})) {
        initializer = nullptr;
    } else if (match({VAR})) {
        initializer = varDeclaration();
    } else {
        initializer = expressionStatement();
    }

    shared_ptr<Expr> condition = nullptr;
    if (!check(SEMICOLON)) {
        condition = expression();
    }
    consume(SEMICOLON, "Expect ';' after loop condition.");

    shared_ptr<Expr> increment = nullptr;
    if (!check(RIGHT_PAREN)) {
        increment = expression();
    }
    consume(RIGHT_PAREN, "Expect ')' after for clauses.");

    shared_ptr<Stmt> body = statement();

    if (increment != nullptr) {
        body = make_shared<Block>(vector<shared_ptr<Stmt>>{body, make_shared<ExpressionStmt>(increment)});
    }
    if (condition == nullptr) {
        condition = make_shared<Literal>(true);
    }
    body = make_shared<WhileStmt>(condition, body);
    if (initializer != nullptr) {
        body = make_shared<Block>(vector<shared_ptr<Stmt>>{initializer, body});
    }
    return body;
}

vector<shared_ptr<Stmt>> Parser::block() {
    vector<shared_ptr<Stmt>> statements;
    while (!check(RIGHT_BRACE) && !isAtEnd()) {
        statements.push_back(declaration());
    }
    consume(RIGHT_BRACE, "Expect '}' after block.");
    return statements;
}

shared_ptr<Stmt> Parser::printStatement() {
    shared_ptr<Expr> value = expression();
    consume(SEMICOLON, "Expect ';' after value.");
    return make_shared<PrintStmt>(value);
}

shared_ptr<Stmt> Parser::expressionStatement() {
    shared_ptr<Expr> expr = expression();
    consume(SEMICOLON, "Expect ';' after expression.");
    return make_shared<ExpressionStmt>(expr);
}

shared_ptr<Expr> Parser::expression() {
    return assignment();
}

shared_ptr<Expr> Parser::assignment() {
    shared_ptr<Expr> expr = equality(); 
    if (match({EQUAL})) {
        Token equals = previous();
        shared_ptr<Expr> value = assignment(); 
        if (auto v = dynamic_pointer_cast<Variable>(expr)) {
            Token name = v->name;
            return make_shared<Assign>(name, value);
        }
        error(equals, "Invalid assignment target."); 
    }
    return expr;
}

shared_ptr<Expr> Parser::equality() {
    shared_ptr<Expr> expr = comparison();
    while (match({BANG_EQUAL, EQUAL_EQUAL})) {
        Token op = previous();
        shared_ptr<Expr> right = comparison();
        expr = make_shared<Binary>(expr, op, right);
    }
    return expr;
}

shared_ptr<Expr> Parser::comparison() {
    shared_ptr<Expr> expr = term();
    while (match({GREATER, GREATER_EQUAL, LESS, LESS_EQUAL})) {
        Token op = previous();
        shared_ptr<Expr> right = term();
        expr = make_shared<Binary>(expr, op, right);
    }
    return expr;
}

shared_ptr<Expr> Parser::term() {
    shared_ptr<Expr> expr = factor();
    while (match({MINUS, PLUS})) {
        Token op = previous();
        shared_ptr<Expr> right = factor();
        expr = make_shared<Binary>(expr, op, right);
    }
    return expr;
}

shared_ptr<Expr> Parser::factor() {
    shared_ptr<Expr> expr = unary();
    while (match({SLASH, STAR})) {
        Token op = previous();
        shared_ptr<Expr> right = unary();
        expr = make_shared<Binary>(expr, op, right);
    }
    return expr;
}

shared_ptr<Expr> Parser::unary() {
    if (match({BANG, MINUS})) {
        Token op = previous();
        shared_ptr<Expr> right = unary();
        return make_shared<Unary>(op, right);
    }
    return call(); 
}

shared_ptr<Expr> Parser::call() {
    shared_ptr<Expr> expr = primary();
    while (true) { 
        if (match({LEFT_PAREN})) {
            expr = finishCall(expr);
        } else {
            break;
        }
    }
    return expr;
}

shared_ptr<Expr> Parser::finishCall(shared_ptr<Expr> callee) {
    vector<shared_ptr<Expr>> arguments;
    if (!check(RIGHT_PAREN)) {
        do {
            if (arguments.size() >= 255) {
                error(peek(), "Can't have more than 255 arguments.");
            }
            arguments.push_back(expression());
        } while (match({COMMA}));
    }
    Token paren = consume(RIGHT_PAREN, "Expect ')' after arguments.");
    return make_shared<Call>(callee, paren, arguments);
}

shared_ptr<Expr> Parser::primary() {
    if (match({FALSE})) return make_shared<Literal>(false);
    if (match({TRUE})) return make_shared<Literal>(true);
    if (match({NIL})) return make_shared<Literal>(any{});

    if (match({NUMBER, STRING})) {
        return make_shared<Literal>(previous().literal);
    }

    if (match({IDENTIFIER})) {
        return make_shared<Variable>(previous());
    }

    if (match({LEFT_PAREN})) {
        shared_ptr<Expr> expr = expression();
        consume(RIGHT_PAREN, "Expect ')' after expression.");
        return make_shared<Grouping>(expr);
    }
    error(peek(), "Expect expression.");
    throw runtime_error("Parse Error");
}

bool Parser::match(const vector<TokenType>& types) {
    for (TokenType type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }
    return false;
}

bool Parser::check(TokenType type) {
    if (isAtEnd()) return false;
    return peek().type == type;
}

Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

bool Parser::isAtEnd() {
    return peek().type == END_OF_FILE;
}

Token Parser::peek() {
    return tokens.at(current);
}

Token Parser::previous() {
    return tokens.at(current - 1);
}

Token Parser::consume(TokenType type, string message) {
    if (check(type)) return advance();
    error(peek(), message);
    throw runtime_error("Parse Error");
}

void Parser::error(Token token, string message) {
    hadError = true;
    if (token.type == END_OF_FILE) {
        cerr << "[line " << token.line << "] Error at end: " << message << endl;
    } else {
        cerr << "[line " << token.line << "] Error at '" << token.lexeme << "': " << message << endl;
    }
}

void Parser::synchronize() {
    advance();
    while (!isAtEnd()) {
        if (previous().type == SEMICOLON) return;
        switch (peek().type) {
            case CLASS: case FUN: case VAR: case FOR: case IF: case WHILE: case PRINT: case RETURN:
                return;
            default:
                advance();
        }
    }
}