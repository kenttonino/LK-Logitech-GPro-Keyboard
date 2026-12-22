CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Werror -Wfatal-errors -Wpedantic -Wall -Wextra
NCURSES_LINKER = -lncursesw
PATH_HOME = ${shell pwd}

HEADERS_GLOBAL = -I${PATH_HOME}/utils
SOURCE_GLOBAL = ${wildcard ./utils/*.c}

# ------------------------------- #
#                                 #
# Scripts for misc_input program. #
#                                 #
# ------------------------------- #
build-misc-input:
	${CXX} ${WARNING_FLAGS} ${HEADERS_GLOBAL} ./misc_input/main.c ${SOURCE_GLOBAL} -o ./build/misc_input
run-misc-input: build-misc-input
	sudo valgrind --leak-check=full --leak-resolution=high --track-origins=yes -s ./build/misc_input

# ---------------------------- #
#                              #
# Scripts for kt_gpro program. #
#                              #
# ---------------------------- #
build-kt-gpro:
	${CXX} ${WARNING_FLAGS} ./src_kt_gpro/main.c ${NCURSES_LINKER} -o ./build/kt-gpro
run-kt-gpro: build-kt-gpro
	./build/kt-gpro
