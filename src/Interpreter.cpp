#include "../include/Interpreter.h"
#include <iostream>
#include <cmath>
#include <typeinfo>

using namespace std;

class ReturnException : public exception {
public:
    any value;
    ReturnException(any value) : value(value) {}
};

class ForgeFunction : public ForgeCallable {
private:
    shared_ptr<Function> declaration;
    shared_ptr<Environment> closure; 

public:
    ForgeFunction(shared_ptr<Function> declaration, shared_ptr<Environment> closure)
        : declaration(declaration), closure(closure) {}

    int arity() override {
        return declaration->params.size();
    }

    any call(Interpreter* interpreter, vector<any> arguments) override {
        auto environment = make_shared<Environment>(closure);
        for (size_t i = 0; i < declaration->params.size(); ++i) {
            environment->define(declaration->params[i].lexeme, arguments[i]);
        }
        try {
            interpreter->executeBlock(declaration->body, environment);
        } catch (ReturnException& returnValue) {
            return returnValue.value;
        }
        return any{};
    }

    string toString() override {
        return "<fn " + declaration->name.lexeme + ">";
    }
};

bool Interpreter::interpret(vector<shared_ptr<Stmt>> statements) {
    try {
        for (const auto& statement : statements) {
            execute(statement);
        }
    } catch (const ReturnException&) {
        cerr << "Runtime error: 'return' outside a function." << endl;
        return false;
    } catch (const runtime_error& error) {
        cerr << "Runtime error: " << error.what() << endl;
        return false;
    }
    return true;
}

void Interpreter::execute(shared_ptr<Stmt> stmt) {
    stmt->accept(this);
}

any Interpreter::evaluate(shared_ptr<Expr> expr) {
    return expr->accept(this);
}

void Interpreter::executeBlock(vector<shared_ptr<Stmt>> statements, shared_ptr<Environment> environment) {
    shared_ptr<Environment> previous = this->environment;
    this->environment = environment;
    try {
        for (const auto& statement : statements) {
            execute(statement);
        }
    } catch (...) {
        this->environment = previous; 
        throw;
    }
    this->environment = previous;
}

any Interpreter::visitCallExpr(shared_ptr<Call> expr) {
    any callee = evaluate(expr->callee);
    vector<any> arguments;
    for (const auto& argument : expr->arguments) {
        arguments.push_back(evaluate(argument));
    }
    shared_ptr<ForgeCallable> function;
    try {
        function = any_cast<shared_ptr<ForgeCallable>>(callee);
    } catch (const bad_any_cast&) {
        throw runtime_error("Can only call functions and classes.");
    }
    if (arguments.size() != function->arity()) {
        throw runtime_error("Expected " + to_string(function->arity()) + 
            " arguments but got " + to_string(arguments.size()) + ".");
    }
    return function->call(this, arguments);
}

void Interpreter::visitFunctionStmt(shared_ptr<Function> stmt) {
    shared_ptr<ForgeCallable> function = make_shared<ForgeFunction>(stmt, environment);
    environment->define(stmt->name.lexeme, function);
}

void Interpreter::visitReturnStmt(shared_ptr<Return> stmt) {
    any value;
    if (stmt->value != nullptr) {
        value = evaluate(stmt->value);
    }
    throw ReturnException(value);
}

void Interpreter::visitBlockStmt(shared_ptr<Block> stmt) {
    executeBlock(stmt->statements, make_shared<Environment>(environment));
}

void Interpreter::visitExpressionStmt(shared_ptr<ExpressionStmt> stmt) {
    evaluate(stmt->expression);
}

void Interpreter::visitPrintStmt(shared_ptr<PrintStmt> stmt) {
    any value = evaluate(stmt->expression);
    cout << stringify(value) << endl;
}

void Interpreter::visitVarStmt(shared_ptr<VarStmt> stmt) {
    any value;
    if (stmt->initializer != nullptr) {
        value = evaluate(stmt->initializer);
    }
    environment->define(stmt->name.lexeme, value);
}

void Interpreter::visitIfStmt(shared_ptr<IfStmt> stmt) {
    if (isTruthy(evaluate(stmt->condition))) {
        execute(stmt->thenBranch);
    } else if (stmt->elseBranch != nullptr) {
        execute(stmt->elseBranch);
    }
}

void Interpreter::visitWhileStmt(shared_ptr<WhileStmt> stmt) {
    while (isTruthy(evaluate(stmt->condition))) {
        execute(stmt->body);
    }
}

any Interpreter::visitVariableExpr(shared_ptr<Variable> expr) {
    return environment->get(expr->name);
}

any Interpreter::visitAssignExpr(shared_ptr<Assign> expr) {
    any value = evaluate(expr->value);
    environment->assign(expr->name, value);
    return value;
}

any Interpreter::visitLiteralExpr(shared_ptr<Literal> expr) {
    return expr->value;
}

any Interpreter::visitGroupingExpr(shared_ptr<Grouping> expr) {
    return evaluate(expr->expression);
}

any Interpreter::visitUnaryExpr(shared_ptr<Unary> expr) {
    any right = evaluate(expr->right);
    switch (expr->op.type) {
        case BANG: return !isTruthy(right);
        case MINUS:
            checkNumberOperand(expr->op, right);
            return -any_cast<double>(right);
        default: return any{};
    }
}

any Interpreter::visitBinaryExpr(shared_ptr<Binary> expr) {
    any left = evaluate(expr->left);
    any right = evaluate(expr->right);
    switch (expr->op.type) {
        case MINUS:
            checkNumberOperands(expr->op, left, right);
            return any_cast<double>(left) - any_cast<double>(right);
        case SLASH:
            checkNumberOperands(expr->op, left, right);
            return any_cast<double>(left) / any_cast<double>(right);
        case STAR:
            checkNumberOperands(expr->op, left, right);
            return any_cast<double>(left) * any_cast<double>(right);
        case PLUS:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return any_cast<double>(left) + any_cast<double>(right);
            }
            if (left.type() == typeid(string) && right.type() == typeid(string)) {
                return any_cast<string>(left) + any_cast<string>(right);
            }
            throw runtime_error("Operands must be two numbers or two strings.");
        case GREATER:
            checkNumberOperands(expr->op, left, right);
            return any_cast<double>(left) > any_cast<double>(right);
        case GREATER_EQUAL:
            checkNumberOperands(expr->op, left, right);
            return any_cast<double>(left) >= any_cast<double>(right);
        case LESS:
            checkNumberOperands(expr->op, left, right);
            return any_cast<double>(left) < any_cast<double>(right);
        case LESS_EQUAL:
            checkNumberOperands(expr->op, left, right);
            return any_cast<double>(left) <= any_cast<double>(right);
        case BANG_EQUAL: return !isEqual(left, right);
        case EQUAL_EQUAL: return isEqual(left, right);
        default: return any{};
    }
}

bool Interpreter::isTruthy(any object) {
    if (!object.has_value()) return false;
    if (object.type() == typeid(bool)) return any_cast<bool>(object);
    return true; 
}

bool Interpreter::isEqual(any a, any b) {
    if (!a.has_value() && !b.has_value()) return true;
    if (!a.has_value()) return false;
    if (a.type() == typeid(double) && b.type() == typeid(double))
        return any_cast<double>(a) == any_cast<double>(b);
    if (a.type() == typeid(bool) && b.type() == typeid(bool))
        return any_cast<bool>(a) == any_cast<bool>(b);
    if (a.type() == typeid(string) && b.type() == typeid(string))
        return any_cast<string>(a) == any_cast<string>(b);
    return false;
}

void Interpreter::checkNumberOperand(Token operatorToken, any operand) {
    if (operand.type() == typeid(double)) return;
    throw runtime_error("Operand must be a number.");
}

void Interpreter::checkNumberOperands(Token operatorToken, any left, any right) {
    if (left.type() == typeid(double) && right.type() == typeid(double)) return;
    throw runtime_error("Operands must be numbers.");
}

string Interpreter::stringify(any object) {
    if (!object.has_value()) return "nil";
    if (object.type() == typeid(double)) {
        string text = to_string(any_cast<double>(object));
        text.erase ( text.find_last_not_of('0') + 1, string::npos );
        if (text.back() == '.') text.pop_back();
        return text;
    }
    if (object.type() == typeid(string)) return any_cast<string>(object);
    if (object.type() == typeid(bool)) return any_cast<bool>(object) ? "true" : "false";
    if (object.type() == typeid(shared_ptr<ForgeCallable>)) {
        return any_cast<shared_ptr<ForgeCallable>>(object)->toString();
    }
    return "unknown";
}