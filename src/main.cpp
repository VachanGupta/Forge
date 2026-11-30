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

// Exit codes follow BSD sysexits.h.
enum Status { OK = 0, USAGE = 64, DATA_ERROR = 65, NO_INPUT = 66, SOFTWARE_ERROR = 70 };

// keep interpreter alive to maintain variable state across REPL lines
static Interpreter interpreter;

Status run(const string& source) {
    Scanner scanner(source);
    vector<Token> tokens = scanner.scanTokens();

    Parser parser(tokens);
    vector<shared_ptr<Stmt>> statements = parser.parse();

    // Do not execute a program that failed to scan or parse.
    if (scanner.hadError || parser.hadError) return DATA_ERROR;

    return interpreter.interpret(statements) ? OK : SOFTWARE_ERROR;
}

int runFile(const char* path) {
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Could not open file " << path << endl;
        return NO_INPUT;
    }
    stringstream buffer;
    buffer << file.rdbuf();
    return run(buffer.str());
}

int runPrompt() {
    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        if (line.empty()) continue;
        run(line);  // errors are reported; the session keeps going
    }
    return OK;
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        cerr << "Usage: forge [script]" << endl;
        return USAGE;
    }
    if (argc == 2) return runFile(argv[1]);
    return runPrompt();
}
