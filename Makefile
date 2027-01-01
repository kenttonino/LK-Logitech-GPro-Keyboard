CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Werror -Wfatal-errors -Wpedantic -Wall -Wextra
NCURSES_LINKER = -lncursesw
PATH_HOME = ${shell pwd}

HEADERS_GLOBAL = -I${PATH_HOME}/utils
SOURCE_GLOBAL = ${wildcard ./utils/*.c}

build-kt-gpro:
	${CXX} ${WARNING_FLAGS} ./src/main.c ${NCURSES_LINKER} -o ./build/kt-gpro
kt-gpro: build-kt-gpro
	sudo ./build/kt-gpro
