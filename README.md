# DriveScript: CPSC 3740 DSL Interpreter (C++)

## 1. Language Overview

**DriveScript** is a driving-themed Domain-Specific Language (DSL) implemented
in C++14 as a three-stage tree-walk interpreter (`Lexer -> Parser -> Evaluator`)
following the **Interpreter design pattern**.

Programs open with `StartEngine` and close with `TurnOffEngine`, statements end
with `!`, and single-line comments begin with `bumperSticker`.

| Concept | DriveScript Keyword / Syntax |
| :--- | :--- |
| Types | `car` (64-bit int), `bus` (boolean), `train` (string) |
| Boolean literals | `green-light` (`true`), `red-light` (`false`) |
| Assignment / Print | `transport` (`=`), `radio` (print) |
| Arithmetic & Modulus | `accelerate` (`+` / concat), `brake` (`-`), `up-shift` (`*`), `down-shift` (`/`), `neutral` (`%`) |
| Relational operators | `same_lane` (`==`), `diff_lane` (`!=`), `slower_than` (`<`), `faster_than` (`>`), `slower_match` (`<=`), `faster_match` (`>=`) |
| Logical operators | `merge` (`&&`), `split` (`||`), `yield` (`!`) |
| Conditionals | `intersection`, `detour intersection`, `detour` |
| Functions & Return | `mechanic name(params) { ... }`, `pitstop expr!` |

---

## 2. Prerequisites

The `Makefile` and `.gitlab-ci.yml` target Linux/Ubuntu with:

- **C++ compiler:** `g++` supporting `-std=c++14`
- **Build tool:** `make`
- **Documentation (optional):** `doxygen` (for `make docs`)
- **Quality checks (optional / CI):** `cpplint`, `cppcheck`, `valgrind`

---

## 3. Building the Interpreter

From the repository root:

```bash
make                # compiles the interpreter into ./calc
make clean          # removes ./calc, object files, temporary files, and docs/code
make clean && make  # clean rebuild from scratch
```

The generated executable is `./calc` (configured via `PROJECT = calc` in `Makefile`).

---

## 4. Running the Interpreter

Pass any DriveScript source file as the single CLI argument:

```bash
./calc <path-to-file>
```

You can also run the bundled arithmetic sample via:

```bash
make run            # runs ./calc example.calc
```

---

## 5. Running the Demonstration Programs

### Program 1: Hello World (`01_hello_world.calc`)

Demonstrates string literals (`train`), variable binding (`transport`), and output (`radio`).

```bash
./calc 01_hello_world.calc
```

Expected output:

```text
Hello World
```

### Program 2: Odd or Even (`02_odd_or_even.calc`)

Demonstrates modulus (`neutral`), equality comparison (`same_lane`), string concatenation (`accelerate`), and `intersection` / `detour` branching.

```bash
./calc 02_odd_or_even.calc
```

Expected output (with the default `car num transport 7!`):

```text
7 is Odd
```

To test other cases (even, `0`, or negative numbers), edit line 4 of `02_odd_or_even.calc` (e.g., `car num transport 8!`, `car num transport 0!`, or `car num transport brake 4!`) and re-run `./calc 02_odd_or_even.calc`.

### Program 3: Recursive Factorial (`03_factorial.calc`)

Demonstrates `mechanic` function definitions, recursion, lexical scope isolation, `intersection` with `slower_match`, and `pitstop` return unwinding.

```bash
./calc 03_factorial.calc
```

Expected output (computes `factorial(4)` and the edge case `factorial(0)`):

```text
24
1
```

To test additional inputs (such as `1!`, `5!`, or `10!`), edit lines 12–16 of `03_factorial.calc` (for example, changing `factorial(4)` to `factorial(5)` -> `120` or `factorial(10)` -> `3628800`, or adding `radio factorial(1)!` -> `1`) and re-run `./calc 03_factorial.calc`.

---

## 6. Testing Error Handling

All lexical, syntax, and runtime errors throw `CalcError`, which `main()` catches and prints cleanly to `stderr` with exit status `1` (never crashing with an unhandled exception):

- **Syntax / lexical errors:** Unexpected characters (`Engine Failure`), missing `TurnOffEngine`, missing `!`, or unterminated string literals (`Out of Gas`).
- **Scope & variable errors:** Referencing or assigning to an undeclared variable, or redeclaring a variable in the same scope (`Car Crash`).
- **Type errors:** Assigning/declaring a mismatched type, passing a mismatched argument type to a function, or using a non-boolean expression in an `intersection` condition.
- **Function & arithmetic errors:** Calling an undefined function, passing too few or too many arguments, exiting a function without a `pitstop`, executing `pitstop` at top level outside any function, or dividing/modulo by zero.

---

## 7. Generating Documentation & Running Checks

```bash
make docs      # generates Doxygen HTML docs in docs/code/html/index.html
make style     # runs cpplint across include/, src/, and src/project/
make static    # runs cppcheck static analysis
make memcheck  # runs valgrind on example.calc
make all       # runs static, style, and memcheck
```

---

## 8. Project Structure

```text
.
├── include/            # Header files (*.h), one class per file (AST, Lexer, Parser, Value, Environment)
├── src/                # Implementation files (*.cpp) corresponding to include/*.h
│   └── project/
│       └── main.cpp    # CLI entry point (reads file, runs Lexer -> Parser -> Program)
├── 01_hello_world.calc # Demo Program 1: Hello World
├── 02_odd_or_even.calc # Demo Program 2: Odd or Even
├── 03_factorial.calc   # Demo Program 3: Recursive Factorial
├── example.calc        # Basic arithmetic sample program
├── Makefile            # Build, run, docs, style, static, and memcheck targets
├── Doxyfile            # Doxygen configuration (outputs to docs/code/)
└── CPPLINT.cfg         # cpplint style rules
```
