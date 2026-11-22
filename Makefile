CXX = gcc
NCURSES_LINKER = -lncursesw

build-kt-gpro:
	${CXX} ./src_kt_gpro/main.c ${NCURSES_LINKER} -o ./build/kt-gpro

run-kt-gpro: build-kt-gpro
	./build/kt-gpro
