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
| Loops | `cruise_while cond { ... }` |
| Strings | `accelerate` (concatenation), `mileage(expr)` (length), `id seat [idx]` (char access) |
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
make                # compiles the interpreter into ./drive
make clean          # removes ./drive, object files, temporary files, and docs/code
make clean && make  # clean rebuild from scratch
```

The generated executable is `./drive` (configured via `PROJECT = drive` in `Makefile`).

---

## 4. Running the Interpreter

Pass any DriveScript source file as the single CLI argument:

```bash
./drive <path-to-file>
```

You can also run the bundled arithmetic sample via:

```bash
make run            # runs ./drive example.drive
```

---

## 5. Running the Demonstration Programs

### Program 1: Hello World (`01_hello_world.drive`)

Demonstrates string literals (`train`), variable binding (`transport`), and output (`radio`).

```bash
./drive 01_hello_world.drive
```

Expected output:

```text
Hello World
```

### Program 2: Odd or Even (`02_odd_or_even.drive`)

Demonstrates modulus (`neutral`), equality comparison (`same_lane`), string concatenation (`accelerate`), and `intersection` / `detour` branching.

```bash
./drive 02_odd_or_even.drive
```

Expected output (with the default `car num transport 7!`):

```text
7 is Odd
```

To test other cases (even, `0`, or negative numbers), edit line 4 of `02_odd_or_even.drive` (e.g., `car num transport 8!`, `car num transport 0!`, or `car num transport brake 4!`) and re-run `./drive 02_odd_or_even.drive`.

### Program 3: Recursive Factorial (`03_factorial.drive`)

Demonstrates `mechanic` function definitions, recursion, lexical scope isolation, `intersection` with `slower_match`, and `pitstop` return unwinding.

```bash
./drive 03_factorial.drive
```

Expected output (computes `factorial(4)` and the edge case `factorial(0)`):

```text
24 is factorial of 4
1 is factorial of 0
```

To test additional inputs (such as `1!`, `5!`, or `10!`), edit lines 12–16 of `03_factorial.drive` (for example, changing `factorial(4)` to `factorial(5)` -> `120` or `factorial(10)` -> `3628800`, or adding `radio factorial(1)!` -> `1`) and re-run `./drive 03_factorial.drive`.

### Program 4: Maximum Occurring Character (`04_max_character.drive`)

Demonstrates string length (`mileage`), indexed character access (`seat [...]`), nested `cruise_while` loops, and tie-breaking (ties go to the character that appears first).

```bash
./drive 04_max_character.drive
```

Expected output (with the default `train text transport "vehicle"!`):

```text
e occurs 2 times
```

To test other inputs (including edge cases such as an empty string `""` or ties like `"aabb"`), edit line 3 of `04_max_character.drive` and re-run `./drive 04_max_character.drive`.

### Program 5: Fascinating Number (`05_fascinating_number.drive`)

Demonstrates `mechanic` functions returning booleans, string concatenation (`accelerate`), `mileage`, `seat [...]`, and nested `cruise_while` loops.

```bash
./drive 05_fascinating_number.drive
```

Expected output (with the default `car number transport 192!`):

```text
192 is fascinating
```

To test other inputs (such as other fascinating numbers like `219` or `273`, or edge cases like a two-digit number `99`, `100`, or `1920`), edit line 41 of `05_fascinating_number.drive` and re-run `./drive 05_fascinating_number.drive`.

---

## 6. Testing Error Handling

All lexical, syntax, and runtime errors throw `DriveError`, which `main()` catches and prints cleanly to `stderr` with exit status `1` (never crashing with an unhandled exception):

- **Syntax / lexical errors:** Unexpected characters (`Engine Failure`), missing `TurnOffEngine`, missing `!`, unterminated string literals, or oversized integer literals (`Out of Gas`).
- **Scope & variable errors:** Referencing or assigning to an undeclared variable, or redeclaring a variable in the same scope (`Car Crash`).
- **Type & bounds errors:** Assigning/declaring a mismatched type, passing a mismatched argument type to a function, using a non-boolean expression in an `intersection` or `cruise_while` condition, or indexing out of bounds with `seat [...]`.
- **Function & arithmetic errors:** Calling an undefined function, passing too few or too many arguments, exiting a function without a `pitstop`, executing `pitstop` at top level outside any function, or dividing/modulo by zero.

---

## 7. Generating Documentation & Running Checks

```bash
make docs      # generates Doxygen HTML docs in docs/code/html/index.html
make style     # runs cpplint across include/, src/, and src/project/
make static    # runs cppcheck static analysis
make memcheck  # runs valgrind on example.drive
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
├── 01_hello_world.drive        # Demo Program 1: Hello World
├── 02_odd_or_even.drive        # Demo Program 2: Odd or Even
├── 03_factorial.drive          # Demo Program 3: Recursive Factorial
├── 04_max_character.drive      # Demo Program 4: Maximum Occurring Character
├── 05_fascinating_number.drive # Demo Program 5: Fascinating Number
├── example.drive               # Basic arithmetic sample program
├── grammar.ebnf               # Final DriveScript EBNF grammar
├── AI_USE.md                  # AI tool usage disclosure
├── Makefile                   # Build, run, docs, style, static, and memcheck targets
├── Doxyfile                   # Doxygen configuration (outputs to docs/code/)
└── CPPLINT.cfg                # cpplint style rules
```

## Authors
- Heidi Andres
- Rosty Barannikov
- Ivana Bilicic
- Ivan He
- Vova Voronin

---
