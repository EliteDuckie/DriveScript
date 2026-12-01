# Calc: starter interpreter for the CPSC 3740 DSL project (C++)

Last Updated: 2026-10-30

Calc is a tiny calculator language. It is a worked example of a lexer, a
recursive-descent parser, and an evaluator built with the Interpreter pattern.
It deliberately leaves out conditionals, loops, functions, strings, and
scoping; designing those for your own language is your job.

## Building and running

```
make            # builds ./calc
make run        # runs ./calc example.calc
./calc FILE     # runs any Calc program
make docs       # generates documentation in docs/code/html
make clean      # removes the executable, temporary files and documentation
```

## Checks (also run by the GitLab pipeline)

```
make style      # cpplint
make static     # cppcheck
make memcheck   # valgrind, running the sample program
make all        # all three
```

Notes:

* The Makefile and .gitlab-ci.yml files are set up to run on Ubuntu.
* The .gitlab-ci.yml file uses the targets in the Makefile.
* These are the tools/commands/apps used:
  * Compiler: g++
  * Version: c++14
  * Style Check: cpplint 1.6.1
  * Static Check: cppcheck 1.90
  * Memory Check: valgrind
  * Documentation: doxygen

Certain assumptions have been made:
* One repo contains the files for one project.
* All header files for the project are found in <code>include/</code> and named <code>*.h</code>, every class must have a header file and the name of the file starts with a capital letter.
* All project source files for the project are named <code>*.cpp</code>.
  * Any needed source files that correspond to header files are found in <code>src/</code>.
  * There is a <code>main.cpp</code> found in <code>src/project/</code>.
* Design documents go in <code>docs/design/</code>.

When you rename the project for your own language, change `PROJECT` in the
Makefile, the `buildProject` job in .gitlab-ci.yml, and the executable name
in .gitignore.
