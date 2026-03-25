#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <map>
#include <string>
#include <any>
#include <memory> 
#include <iostream>
#include "Token.h"

class Environment {
public:
    std::shared_ptr<Environment> enclosing; 

    Environment() : enclosing(nullptr) {}
    Environment(std::shared_ptr<Environment> enclosing) : enclosing(enclosing) {}

    void define(std::string name, std::any value) {
        values[name] = value;
    }

    void assign(Token name, std::any value) {
        if (values.count(name.lexeme)) {
            values[name.lexeme] = value;
            return;
        }

        if (enclosing != nullptr) {
            enclosing->assign(name, value);
            return;
        }

        throw std::runtime_error("Undefined variable '" + name.lexeme + "'.");
    }

    std::any get(Token name) {
        if (values.count(name.lexeme)) {
            return values[name.lexeme];
        }

        if (enclosing != nullptr) {
            return enclosing->get(name);
        }

        throw std::runtime_error("Undefined variable '" + name.lexeme + "'.");
    }

private:
    std::map<std::string, std::any> values;
};

#endif