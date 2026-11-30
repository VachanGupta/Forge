#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "Expr.h"
#include "Stmt.h"
#include "Environment.h"
#include <any>
#include <string>
#include <iostream>
#include <vector>
#include <memory>

class Interpreter; 

class ForgeCallable {
public:
    virtual ~ForgeCallable() = default;
    virtual int arity() = 0; 
    virtual std::any call(Interpreter* interpreter, std::vector<std::any> arguments) = 0;
    virtual std::string toString() = 0;
};

class Interpreter : public Visitor<std::any>, public StmtVisitor<void> {
public:
    std::shared_ptr<Environment> globals{new Environment()};

    Interpreter() {
        environment = globals;
    }

    // Returns false if a runtime error stopped execution.
    bool interpret(std::vector<std::shared_ptr<Stmt>> statements);

    void executeBlock(std::vector<std::shared_ptr<Stmt>> statements, std::shared_ptr<Environment> environment);

    std::any visitLiteralExpr(std::shared_ptr<Literal> expr) override;
    std::any visitGroupingExpr(std::shared_ptr<Grouping> expr) override;
    std::any visitUnaryExpr(std::shared_ptr<Unary> expr) override;
    std::any visitBinaryExpr(std::shared_ptr<Binary> expr) override;
    std::any visitVariableExpr(std::shared_ptr<Variable> expr) override;
    std::any visitAssignExpr(std::shared_ptr<Assign> expr) override;
    std::any visitCallExpr(std::shared_ptr<Call> expr) override; 

    void visitExpressionStmt(std::shared_ptr<ExpressionStmt> stmt) override;
    void visitPrintStmt(std::shared_ptr<PrintStmt> stmt) override;
    void visitVarStmt(std::shared_ptr<VarStmt> stmt) override;
    void visitBlockStmt(std::shared_ptr<Block> stmt) override;
    void visitIfStmt(std::shared_ptr<IfStmt> stmt) override;
    void visitWhileStmt(std::shared_ptr<WhileStmt> stmt) override;
    void visitFunctionStmt(std::shared_ptr<Function> stmt) override; 
    void visitReturnStmt(std::shared_ptr<Return> stmt) override;    

private:
    std::shared_ptr<Environment> environment;

    void execute(std::shared_ptr<Stmt> stmt);
    std::any evaluate(std::shared_ptr<Expr> expr);
    bool isTruthy(std::any object);
    bool isEqual(std::any a, std::any b);
    void checkNumberOperand(Token operatorToken, std::any operand);
    void checkNumberOperands(Token operatorToken, std::any left, std::any right);
    std::string stringify(std::any object);
};

#endif