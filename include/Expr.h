#ifndef EXPR_H
#define EXPR_H

#include "Token.h"
#include <vector>
#include <memory>
#include <any>

class Binary;
class Grouping;
class Literal;
class Unary;
class Variable;
class Assign;
class Call;

template <typename R>
class Visitor {
public:
    virtual R visitBinaryExpr(std::shared_ptr<Binary> expr) = 0;
    virtual R visitGroupingExpr(std::shared_ptr<Grouping> expr) = 0;
    virtual R visitLiteralExpr(std::shared_ptr<Literal> expr) = 0;
    virtual R visitUnaryExpr(std::shared_ptr<Unary> expr) = 0;
    virtual R visitVariableExpr(std::shared_ptr<Variable> expr) = 0;
    virtual R visitAssignExpr(std::shared_ptr<Assign> expr) = 0;
    virtual R visitCallExpr(std::shared_ptr<Call> expr) = 0; 
    virtual ~Visitor() = default;
};

class Expr {
public:
    virtual ~Expr() = default;
    virtual std::any accept(Visitor<std::any>* visitor) = 0;
};

class Binary : public Expr {
public:
    std::shared_ptr<Expr> left;
    Token op;
    std::shared_ptr<Expr> right;
    Binary(std::shared_ptr<Expr> left, Token op, std::shared_ptr<Expr> right)
        : left(std::move(left)), op(op), right(std::move(right)) {}
    std::any accept(Visitor<std::any>* visitor) override {
        return visitor->visitBinaryExpr(std::make_shared<Binary>(*this));
    }
};

class Grouping : public Expr {
public:
    std::shared_ptr<Expr> expression;
    Grouping(std::shared_ptr<Expr> expression) : expression(std::move(expression)) {}
    std::any accept(Visitor<std::any>* visitor) override {
        return visitor->visitGroupingExpr(std::make_shared<Grouping>(*this));
    }
};

class Literal : public Expr {
public:
    std::any value;
    Literal(std::any value) : value(value) {}
    std::any accept(Visitor<std::any>* visitor) override {
        return visitor->visitLiteralExpr(std::make_shared<Literal>(*this));
    }
};

class Unary : public Expr {
public:
    Token op;
    std::shared_ptr<Expr> right;
    Unary(Token op, std::shared_ptr<Expr> right) : op(op), right(std::move(right)) {}
    std::any accept(Visitor<std::any>* visitor) override {
        return visitor->visitUnaryExpr(std::make_shared<Unary>(*this));
    }
};

class Variable : public Expr {
public:
    Token name;
    Variable(Token name) : name(name) {}
    std::any accept(Visitor<std::any>* visitor) override {
        return visitor->visitVariableExpr(std::make_shared<Variable>(*this));
    }
};

class Assign : public Expr {
public:
    Token name;
    std::shared_ptr<Expr> value;
    Assign(Token name, std::shared_ptr<Expr> value) : name(name), value(value) {}
    std::any accept(Visitor<std::any>* visitor) override {
        return visitor->visitAssignExpr(std::make_shared<Assign>(*this));
    }
};


class Call : public Expr {
public:
    std::shared_ptr<Expr> callee; 
    Token paren; 
    std::vector<std::shared_ptr<Expr>> arguments;

    Call(std::shared_ptr<Expr> callee, Token paren, std::vector<std::shared_ptr<Expr>> arguments)
        : callee(callee), paren(paren), arguments(arguments) {}

    std::any accept(Visitor<std::any>* visitor) override {
        return visitor->visitCallExpr(std::make_shared<Call>(*this));
    }
};

#endif