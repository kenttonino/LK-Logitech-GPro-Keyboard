#ifndef STATE_H
#define STATE_H
#include <stddef.h>

extern void state_path(char *out, size_t n);
extern void state_save(const int *rgb, int target);
extern void state_load(int *rgb, int *target);

#endif
