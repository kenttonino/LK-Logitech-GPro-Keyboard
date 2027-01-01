CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Werror -Wfatal-errors -Wpedantic -Wall -Wextra
NCURSES_LINKER = -lncursesw
PATH_HOME = ${shell pwd}

HEADERS_GLOBAL = -I${PATH_HOME}/utils
SOURCE_GLOBAL = ${wildcard ./utils/*.c}

# ---------------------------- #
#                              #
# Scripts for kt_gpro program. #
#                              #
# ---------------------------- #
build-kt-gpro:
	${CXX} ${WARNING_FLAGS} ./src_kt_gpro/main.c ${NCURSES_LINKER} -o ./build/kt-gpro
kt-gpro: build-kt-gpro
	sudo ./build/kt-gpro
