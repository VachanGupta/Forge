# Forge

Forge is an interpreter for a small, dynamically typed scripting language,
written from scratch in C++17. It has a hand-written scanner, a
recursive-descent parser, and a tree-walking evaluator with lexical scope,
first-class functions and closures.

```forge
fun makeCounter() {
  var count = 0;
  fun increment() {
    count = count + 1;
    return count;
  }
  return increment;
}

var next = makeCounter();
print next(); // 1
print next(); // 2

for (var i = 0; i < 5; i = i + 1) print i * i;
```

## Build

Requires a C++17 compiler (GCC or Clang) and CMake 3.10+.

```bash
cmake -S . -B build
cmake --build build
```

The binary is `build/forge`.

## Run

```bash
./build/forge examples/fibonacci.forge   # run a script
./build/forge                            # start the REPL (Ctrl+D to exit)
```

Exit status follows `sysexits.h`: `0` on success, `65` for a scan or parse
error (nothing is executed), `70` for a runtime error, `66` if the script
cannot be opened.

## Language

| Feature | Syntax |
| --- | --- |
| Values | numbers (double), strings, `true` / `false`, `nil` |
| Variables | `var x = 10;` (uninitialised variables are `nil`) |
| Operators | `+ - * /`, unary `-` and `!`, `== != < <= > >=`, `+` also concatenates strings |
| Control flow | `if` / `else`, `while`, `for (init; cond; incr)` |
| Functions | `fun name(a, b) { return a + b; }`, recursion, closures, functions as values |
| Output | `print expr;` |
| Comments | `// to end of line` |

`nil` and `false` are falsy; every other value is truthy. `and`, `or`,
`class`, `this` and `super` are reserved words but are not implemented yet.

## Design

```
source ──► Scanner ──► tokens ──► Parser ──► AST ──► Interpreter
```

- **Scanner** (`src/Scanner.cpp`) turns source text into tokens in one pass,
  tracking line numbers for error messages.
- **Parser** (`src/Parser.cpp`) is recursive descent with one function per
  precedence level (assignment → equality → comparison → term → factor →
  unary → call → primary). After a syntax error it resynchronises at the next
  statement boundary so it can report more than one error per run. `for` loops
  are desugared into a block containing a `while` loop, so the interpreter
  only needs one looping construct.
- **AST** (`include/Expr.h`, `include/Stmt.h`) uses the visitor pattern, so
  each pass over the tree is a separate class rather than code spread across
  node types.
- **Interpreter** (`src/Interpreter.cpp`) evaluates the tree directly. Values
  are `std::any`; `nil` is an empty `std::any`. Scopes are a chain of
  `Environment` objects held by `shared_ptr`. A function value keeps a pointer
  to the environment it was declared in, which is what makes closures work,
  and `return` unwinds the C++ stack with an exception carrying the value.

The grammar and overall architecture follow the Lox language from Robert
Nystrom's *Crafting Interpreters*.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

Each program in `tests/cases/` is run and its stdout is compared with the
matching `.out` file; an optional `.code` file holds the expected exit status.
The cases cover arithmetic, strings, `nil` semantics, control flow, scoping,
closures, recursion, and parse, runtime and arity errors.

## Layout

```
include/    AST node types, token types, environment, interpreter interface
src/        scanner, parser, interpreter, entry point
examples/   sample programs
tests/      language test cases and runner
```
