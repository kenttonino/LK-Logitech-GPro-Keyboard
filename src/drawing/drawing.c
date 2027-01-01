#include <ncurses.h>
#include "../types/types.h"

// Picks the on-screen color for the TUI.
// Converts and RGB color into the closes of the terminals 256 colors so TUI can show a preview.
int drawing_cube(const int *rgb) {
  return 16 + 36 * ((rgb[0] * 5 + 127) / 255) + 6 * ((rgb[1] * 5 + 127) / 255) + (rgb[2] * 5 + 127) / 255;
}

// Switches the drawing color.
// Everything draw after it appears in color n on a black background.
void drawing_color_on(int n) {
  if (has_colors() && COLORS >= 256) {
    init_pair(n, n, COLOR_BLACK);
    attron(COLOR_PAIR(n));
  }
}

// Resets drawing to normal.
void drawing_color_off(void) {
  attrset(A_NORMAL);
}

// Draws the titled box with rounded corners.
void drawing_box_panel(State state, int y, int x, int h, int w, int color, const char *title) {
  drawing_color_on(color);
  mvaddstr(state.origin_y + y, state.origin_x + x, "╭");
  mvaddstr(state.origin_y + y, state.origin_x + x + w - 1, "╮");
  mvaddstr(state.origin_y + y + h - 1, state.origin_x + x, "╰");
  mvaddstr(state.origin_y + y + h - 1, state.origin_x + x + w - 1, "╯");
  for (int i = 1; i < w - 1; i++) {
    mvaddstr(state.origin_y + y, state.origin_x + x + i, "─");
    mvaddstr(state.origin_y + y + h - 1, state.origin_x + x + i, "─");
  }

  for (int i = 1; i < h - 1; i++) {
    mvaddstr(state.origin_y + y + i, state.origin_x + x, "│");
    mvaddstr(state.origin_y + y + i, state.origin_x + x + w - 1, "│");
  }

  drawing_color_off();
  attron(A_BOLD);
  mvprintw(state.origin_y + y, state.origin_x + x + 2, " %s ", title);
  drawing_color_off();
}

void drawing_sliders(State state, const int *rgb, int row) {
  const char *names[] = {"R", "G", "B"};

  drawing_box_panel(state, 1, 1, 7, 68, 67, "color");
  for (int i = 0; i < 3; i++) {
    if (i == row) {
      attron(A_REVERSE | A_BOLD);
    }

    mvprintw(state.origin_y + 3 + i, state.origin_x + 4, " %s ", names[i]);
    drawing_color_off();
    move(state.origin_y + 3 + i, state.origin_x + 9);
    for (int j = 0; j < 48; j++) {
      int level = j * 255 / 47;
      int c[3] = {0, 0, 0};

      c[i] = level < 60 ? 60 : level;
      if (j < (rgb[i] * 48 + 127) / 255) {
        drawing_color_on(drawing_cube(c));
        addstr("■");
      } else {
        drawing_color_on(238);
        addstr("·");
      }

      drawing_color_off();
    }

    printw("  %3d", rgb[i]);
  }
}
