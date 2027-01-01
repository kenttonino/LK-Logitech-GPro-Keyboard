#ifndef DRAWING_H
#define DRAWING_H
#include "../types/types.h"

extern int drawing_cube(const int *rgb);
extern void drawing_color_on(int n);
extern void drawing_color_off(void);
extern void drawing_box_panel(State state, int y, int x, int h, int w, int color, const char *title);
extern void drawing_sliders(State state, const int *rgb, int row);
extern void drawing_keyboard(State state, const int *rgb, int target);
extern void drawing_refresh(
  State state,
  const int *rgb,
  int row,
  int target,
  int live,
  const char *msg,
  int presets[8][3]
);

#endif
