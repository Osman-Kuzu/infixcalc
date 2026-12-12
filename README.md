# infixcalc
infixcalc evaluates a single infix arithmetic expression from the command line without using an eval facility.
## What it does
It supports decimal and integer numbers, parentheses, unary minus, and the binary operators +, -, *, and /. Multiplication and division precede addition and subtraction, and parentheses can override precedence. Invalid input, including division by zero, unbalanced parentheses, unknown characters, or an empty expression, prints a short error to stderr and exits 1; an incorrect number of arguments prints usage and exits 2.
## Quick start
```
g++ -std=c++17 -O2 -o infixcalc.exe infixcalc.cpp && .\infixcalc.exe "2+3*4"
```
```
14
```
The output is the evaluated result: multiplication happens before addition, so 2 + (3 × 4) is 14.
## Tests
```
g++ -std=c++17 -O2 -o test_infixcalc.exe test_infixcalc.cpp && .\test_infixcalc.exe
```
The implementation and tests use only the C++ standard library; there are no external dependencies.
## Roadmap
Further work is tracked in [ROADMAP.md](ROADMAP.md), including a REPL mode.
