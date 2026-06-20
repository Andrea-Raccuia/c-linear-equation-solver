Markdown

# Linear Equation Solver in C

A lightweight C program designed to parse and solve first-degree linear equations (e.g., `2x + 5 = 10 - 3x`). The project features custom dynamic string manipulation, showcasing low-level memory management in C through custom implementations of string splitting and array push-back operations.

## 🚀 Features
- **Dynamic Memory Allocation**: Uses `malloc` and `realloc` to handle dynamic arrays and string tokens efficiently.
- **Custom Tokenizer**: Splits equations into operators, unknowns (variables), and constant terms.
- **Robust Cleanup**: Carefully manages the heap by freeing all allocated memory blocks upon termination to prevent leaks.

## 🛠️ How to Compile and Run

### Prerequisites
Make sure you have a C compiler (such as `gcc`) and `make` installed on your system.

### Compilation
To compile the project, open your terminal in the root directory and run:
```bash
make

This will compile the source code and generate an executable named risolutore.

### Execution

Run the executable using the following command:

Bash

./risolutore

### Cleaning Up

To remove the generated executable and clean up your workspace, run:
Bash

make clean

### 📋 Usage & Formatting Note

The parser relies on space-separated tokens to successfully identify terms. When prompted, ensure you input the equation using spaces between operators and numbers, like this:
Plaintext

2x + 5 = 10 - 3x

### 📂 File Structure

    src/eq1_g.c: The main source code file containing the parsing logic, memory handling, and math solver.

    Makefile: Script to automate compilation.

    README.md: Project documentation.


### Un piccolo suggerimento per Git:
Quando farai il commit per aggiungere questo file, puoi usare un messaggio in inglese per mantenere il repository coerente, ad esempio:
```bash
git add README.md
git commit -m "Add English README documentation"
