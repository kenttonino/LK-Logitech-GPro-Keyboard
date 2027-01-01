CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Werror -Wfatal-errors -Wpedantic -Wall -Wextra
NCURSES_LINKER = -lncursesw
PWD = ${shell pwd}

HEADERS = -I${PWD}/src/drawing -I${PWD}/src/hidraw -I${PWD}/src/keyboard -I${PWD}/src/state -I${PWD}/src/types
SOURCES = ${wildcard ./src/drawing/*.c} ${wildcard ./src/hidraw/*.c} ${wildcard ./src/state/*.c} ${wildcard ./src/keyboard/*.c}
build-kt-gpro:
	${CXX} ${WARNING_FLAGS} ${HEADERS} ./src/main.c ${NCURSES_LINKER} ${SOURCES} -o ./build/kt-gpro
kt-gpro: build-kt-gpro
	sudo ./build/kt-gpro
