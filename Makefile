CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Werror -Wfatal-errors -Wpedantic -Wall -Wextra
NCURSES_LINKER = -lncursesw
PATH_HOME = ${shell pwd}

HEADERS_GLOBAL = -I${PATH_HOME}/utils
SOURCE_GLOBAL = ${wildcard ./utils/*.c}

# ----------------------------------------- #
#                                           #
# Scripts for research-input-event program. #
#                                           #
# ----------------------------------------- #
build-research-input-event:
	${CXX} ${WARNING_FLAGS} ${HEADERS_GLOBAL} ./research_input_event/main.c ${SOURCE_GLOBAL} -o ./build/research_input_event
run-research-input-event: build-research-input-event
	sudo valgrind --leak-check=full --leak-resolution=high --track-origins=yes -s ./build/research_input_event --event=${event}

# ---------------------------- #
#                              #
# Scripts for kt_gpro program. #
#                              #
# ---------------------------- #
build-kt-gpro:
	${CXX} ${WARNING_FLAGS} ./src_kt_gpro/main.c ${NCURSES_LINKER} -o ./build/kt-gpro
run-kt-gpro: build-kt-gpro
	./build/kt-gpro
