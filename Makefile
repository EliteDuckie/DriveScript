# Revision History -- at the bottom of the document
################################################################################
# The targets in this file are used in .gitlab-ci.yml and  the files created
# are found in the .gitignore
################################################################################
# Changing any names below can change the target names which will require that
# you update .gitlab_ci.yml and .gitignore
################################################################################

################################################################################
# Variable definitions
################################################################################

# Executable names
PROJECT = calc

# Sample program run by the run and memcheck targets
EXAMPLE = example.calc

# Compilation command and flags
CXX=g++
CXXVERSION= -std=c++14
CXXFLAGS= ${CXXVERSION} -g

# Directories
SRC_DIR = src
PROJECT_SRC_DIR = src/project
SRC_INCLUDE = include
INCLUDE = -I ${SRC_INCLUDE}

# Tool variables
STATIC_ANALYSIS = cppcheck
STYLE_CHECK = cpplint
DOXYGEN = doxygen

################################################################################
# Targets
################################################################################

# Default goal
.DEFAULT_GOAL := ${PROJECT}

################################################################################
# Clean-up targets
################################################################################
.PHONY: clean-exec
clean-exec:
	rm -rf ${PROJECT} ${PROJECT}.exe

.PHONY: clean-obj
clean-obj:
	rm -rf ${SRC_DIR}/*.o ${PROJECT_SRC_DIR}/*.o

.PHONY: clean-temp
clean-temp:
	rm -rf *~ \#* .\#* \
	${SRC_DIR}/*~ ${SRC_DIR}/\#* ${SRC_DIR}/.\#* \
	${SRC_INCLUDE}/*~ ${SRC_INCLUDE}/\#* ${SRC_INCLUDE}/.\#* \
	${PROJECT_SRC_DIR}/*~ ${PROJECT_SRC_DIR}/\#* ${PROJECT_SRC_DIR}/.\#* \

.PHONY: clean-docs
clean-docs:
	rm -rf docs/code

.PHONY: clean
clean: clean-exec clean-obj clean-temp clean-docs

################################################################################
# Compilaton targets
################################################################################

# default rule for compiling .cc to .o
%.o: %.cpp
	${CXX} ${CXXFLAGS} -c $< -o $@

# Compilation targets
# compilation for making the project
# using the files in include, src, and src/project
${PROJECT}: ${SRC_DIR} ${PROJECT_SRC_DIR} clean-exec
	${CXX} ${CXXFLAGS} -o ${PROJECT} ${INCLUDE} \
	${SRC_DIR}/*.cpp ${PROJECT_SRC_DIR}/*.cpp

# To run the interpreter on the sample program
.PHONY: run
run: ${PROJECT}
	./${PROJECT} ${EXAMPLE}

################################################################################
# Test targets
################################################################################

# To perform all tests
all: static style memcheck

# To perform the memory checks
memcheck: ${PROJECT}
	valgrind --tool=memcheck --leak-check=yes --error-exitcode=1 \
	./${PROJECT} ${EXAMPLE}

# To perform the static check
static: ${SRC_DIR}
	${STATIC_ANALYSIS} --verbose --enable=all ${SRC_DIR} \
	${SRC_INCLUDE} --suppress=missingInclude --suppress=missingIncludeSystem \
	--suppress=normalCheckLevelMaxBranches --error-exitcode=1


# To perform the style check
style: ${SRC_DIR} ${SRC_INCLUDE} ${PROJECT_SRC_DIR}
	${STYLE_CHECK} ${SRC_DIR}/* ${SRC_INCLUDE}/* \
	${PROJECT_SRC_DIR}/*

################################################################################
# Documentation targets
################################################################################

# To produce the code documentation in docs/code/html
.PHONY: docs
docs:
	${DOXYGEN} Doxyfile

# To produce version report
.PHONY: version
version:
	cppcheck --version
	cpplint --version
	gcc --version
	${VERSION}
	valgrind --version


################################################################################
# Revision History
################################################################################
# Updated: 2026-10-30 Dr. J. Anvik <john.anvik@uleth.ca>
#  Adapted for the Calc starter interpreter (CPSC 3740 DSL project):
#  project name calc, run and docs targets, memcheck runs the sample program,
#  default goal and clean-obj fixed to use defined names.
################################################################################
# Updated: 2026-01-07 Nicole wilson <n.wilson@uleth.ca>
# Added --suppress=missingIncludeSystem to the static check command
# Added version target
################################################################################
# Updated: 2022-12-15 Nicole Wilson <n.wilson@uleth.ca>
#  Removed all references to OS as the pipelines are now running on Ubuntu
################################################################################
# Updated: 2022-10-19 Dr. J. Anvik <john.anvik@uleth.ca>
#  Changed the static command to make the pipeline fail on exit with errors.
################################################################################
# Updated: 2022-09-11 Nicole Wilson <n.wilson@uleth.ca>
#  Added reference to OS in setting of STYLE_CHECK.
#  This is a temporary measure until the pipelines are running on Ubuntu
################################################################################
