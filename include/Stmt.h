#ifndef STMT_H
#define STMT_H

#include "Expr.h"
#include "Token.h"
#include <memory>
#include <vector>

class ExpressionStmt;
class PrintStmt;
class VarStmt;
class Block;
class IfStmt;
class WhileStmt;
class Function; 
class Return;   

template <typename R>
class StmtVisitor {
public:
    virtual R visitExpressionStmt(std::shared_ptr<ExpressionStmt> stmt) = 0;
    virtual R visitPrintStmt(std::shared_ptr<PrintStmt> stmt) = 0;
    virtual R visitVarStmt(std::shared_ptr<VarStmt> stmt) = 0;
    virtual R visitBlockStmt(std::shared_ptr<Block> stmt) = 0;
    virtual R visitIfStmt(std::shared_ptr<IfStmt> stmt) = 0;
    virtual R visitWhileStmt(std::shared_ptr<WhileStmt> stmt) = 0;
    virtual R visitFunctionStmt(std::shared_ptr<Function> stmt) = 0;
    virtual R visitReturnStmt(std::shared_ptr<Return> stmt) = 0;    
    virtual ~StmtVisitor() = default;
};

class Stmt {
public:
    virtual ~Stmt() = default;
    virtual void accept(StmtVisitor<void>* visitor) = 0;
};

class ExpressionStmt : public Stmt {
public:
    std::shared_ptr<Expr> expression;
    ExpressionStmt(std::shared_ptr<Expr> expression) : expression(expression) {}
    void accept(StmtVisitor<void>* visitor) override {
        visitor->visitExpressionStmt(std::make_shared<ExpressionStmt>(*this));
    }
};

class PrintStmt : public Stmt {
public:
    std::shared_ptr<Expr> expression;
    PrintStmt(std::shared_ptr<Expr> expression) : expression(expression) {}
    void accept(StmtVisitor<void>* visitor) override {
        visitor->visitPrintStmt(std::make_shared<PrintStmt>(*this));
    }
};

class VarStmt : public Stmt {
public:
    Token name;
    std::shared_ptr<Expr> initializer;
    VarStmt(Token name, std::shared_ptr<Expr> initializer) 
        : name(name), initializer(initializer) {}
    void accept(StmtVisitor<void>* visitor) override {
        visitor->visitVarStmt(std::make_shared<VarStmt>(*this));
    }
};

class Block : public Stmt {
public:
    std::vector<std::shared_ptr<Stmt>> statements;
    Block(std::vector<std::shared_ptr<Stmt>> statements) : statements(statements) {}
    void accept(StmtVisitor<void>* visitor) override {
        visitor->visitBlockStmt(std::make_shared<Block>(*this));
    }
};

class IfStmt : public Stmt {
public:
    std::shared_ptr<Expr> condition;
    std::shared_ptr<Stmt> thenBranch;
    std::shared_ptr<Stmt> elseBranch;

    IfStmt(std::shared_ptr<Expr> condition, std::shared_ptr<Stmt> thenBranch, std::shared_ptr<Stmt> elseBranch)
        : condition(condition), thenBranch(thenBranch), elseBranch(elseBranch) {}

    void accept(StmtVisitor<void>* visitor) override {
        visitor->visitIfStmt(std::make_shared<IfStmt>(*this));
    }
};

class WhileStmt : public Stmt {
public:
    std::shared_ptr<Expr> condition;
    std::shared_ptr<Stmt> body;

    WhileStmt(std::shared_ptr<Expr> condition, std::shared_ptr<Stmt> body)
        : condition(condition), body(body) {}

    void accept(StmtVisitor<void>* visitor) override {
        visitor->visitWhileStmt(std::make_shared<WhileStmt>(*this));
    }
};

class Function : public Stmt {
public:
    Token name;
    std::vector<Token> params;
    std::vector<std::shared_ptr<Stmt>> body;

    Function(Token name, std::vector<Token> params, std::vector<std::shared_ptr<Stmt>> body)
        : name(name), params(params), body(body) {}

    void accept(StmtVisitor<void>* visitor) override {
        visitor->visitFunctionStmt(std::make_shared<Function>(*this));
    }
};

class Return : public Stmt {
public:
    Token keyword;
    std::shared_ptr<Expr> value;

    Return(Token keyword, std::shared_ptr<Expr> value)
        : keyword(keyword), value(value) {}

    void accept(StmtVisitor<void>* visitor) override {
        visitor->visitReturnStmt(std::make_shared<Return>(*this));
    }
};

#endif