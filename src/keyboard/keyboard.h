#ifndef KEYBOARD_H
#define KEYBOARD_H
#include "../types/types.h"

extern const char *keyboard_apply(int *rgb, int target_zone);
extern const char *keyboard_read_hex(State state, int *rgb);

#endif
