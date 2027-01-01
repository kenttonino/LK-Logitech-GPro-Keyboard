CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Werror -Wfatal-errors -Wpedantic -Wall -Wextra
NCURSES_LINKER = -lncursesw
PWD = ${shell pwd}

HEADERS = -I${PWD}/src/hidraw
SOURCES = ${wildcard ./src/hidraw/*.c}
build-kt-gpro:
	${CXX} ${WARNING_FLAGS} ${HEADERS} ./src/main.c ${NCURSES_LINKER} ${SOURCES} -o ./build/kt-gpro
kt-gpro: build-kt-gpro
	sudo ./build/kt-gpro
