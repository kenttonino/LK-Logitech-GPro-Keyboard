CXX = gcc

# -------------------- #
# Kernel Space Scripts #
# -------------------- #
build-kernel-space:
	${CXX} ./src_kernel_space/main.c -o ./build/lk-gpro-kernel
run-kernel: build-kernel-space
	./build/lk-gpro-kernel

# ------------------ #
# User Space Scripts #
# ------------------ #
build-user-space:
	${CXX} ./src_user_space/main.c -o ./build/lk-gpro-user
run-user: build-user-space
	./build/lk-gpro-user
