CXX = gcc

# -------------------- #
# Kernel Space Scripts #
# -------------------- #
build-kt-gprolkm:
	${CXX} ./src_kernel_space/main.c -o ./build/kt-gprolkm

# ------------------ #
# User Space Scripts #
# ------------------ #
build-kt-gprod:
	${CXX} ./src_user_space/kt-gprod/main.c -o ./build/kt-gprod
NCURSES_LINKER = -lncursesw
build-kt-gproctl:
	${CXX} ./src_user_space/kt-gproctl/main.c ${NCURSES_LINKER} -o ./build/kt-gproctl
run-kt-gprod: build-kt-gprod
	./build/kt-gprod
run-kt-gproctl: build-kt-gproctl
	./build/kt-gproctl
