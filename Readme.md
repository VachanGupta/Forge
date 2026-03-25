Forge Language Interpreter
Forge is a custom, Turing-complete programming language interpreter built from scratch in C++. It features a hand-written lexer, a recursive-descent parser, and a tree-walking interpreter with support for closures and recursion.

Features
Data Types: Numbers, Strings, Booleans, Nil.

Variables: Dynamic typing with lexical scoping (var x = 10;).

Control Flow: if, else, while, and for loops.

Functions: First-class functions, closures, and recursion.

Arithmetic & Logic: Full support for standard operators (+, -, *, /, ==, !=, etc.).

Comments: C-style comments (//).

Build Instructions
You need a C++ compiler (GCC or Clang) and CMake installed on your system.

Clone or Download this repository.

Navigate to the project root in your terminal.

Build the project using these commands:

# Create a build directory to keep the project clean
mkdir build
cd build

# Generate the Makefile
cmake ..

# Compile the source code
make


How to Run
Once built, the executable forge will be located inside the build directory.

1. Interactive Mode (REPL)
To run the interpreter line-by-line, simply run the executable without arguments:
./forge


Type Ctrl+C to exit.

2. File Mode
To run a specific script, pass the file path as an argument.

Running the Examples
Assuming you are still inside the build directory, you can run the included example scripts like this:

Run Addition Example:
./forge ../addition.forge

Expected Output: 30

Run Fibonacci Example:

./forge ../fibonacci.forge

Project Structure
src/: Contains the C++ implementation files (Scanner.cpp, Parser.cpp, Interpreter.cpp, main.cpp).

include/: Header files defining the AST and Interpreter interfaces.

CMakeLists.txt: Build configuration.

*.forge: Example scripts written in the Forge language.

