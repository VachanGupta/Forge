#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory> 

#include "../include/Scanner.h"
#include "../include/Token.h"
#include "../include/Parser.h"
#include "../include/Interpreter.h"

using namespace std;

// keep interpreter alive to maintain variable state
static Interpreter interpreter;

void run(string source) {
    Scanner scanner(source);
    vector<Token> tokens = scanner.scanTokens();

    Parser parser(tokens);
    vector<shared_ptr<Stmt>> statements = parser.parse();

    if (statements.empty()) return; 

    try {
        interpreter.interpret(statements);
    } catch (const exception& e) {
        cerr << "Runtime Error: " << e.what() << endl;
    }
}

void runFile(const char* path) {
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Could not open file " << path << endl;
        exit(1);
    }
    stringstream buffer;
    buffer << file.rdbuf();
    run(buffer.str());
}

void runPrompt() {
    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        if (line.empty()) continue;
        run(line);
    }
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        cout << "Usage: forge [script]" << endl;
        return 64;
    } else if (argc == 2) {
        runFile(argv[1]);
    } else {
        runPrompt();
    }
}