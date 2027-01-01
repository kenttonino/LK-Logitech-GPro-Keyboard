#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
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

// Draw the color sliders.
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

// Draw the keyboard similar to the logitech G-Pro keyboard.
void drawing_keyboard(State state, const int *rgb, int target) {
  static const int main_keys[6][18] = {
    {4, -4, 4, 4, 4, 4, -2, 4, 4, 4, 4, -2, 4, 4, 4, 4},
    {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 8},
    {6, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 6},
    {7, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 9},
    {9, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 11},
    {5, 5, 5, 25, 5, 5, 5, 5}
  };
  static const int nav_keys[6] = {7, 7, 7, 0, 2, 7};
  int keys = target == 2 ? 240 : drawing_cube(rgb);
  int logo = target == 1 ? 240 : drawing_cube(rgb);
  int left = 7;

  drawing_box_panel(state, 8, 1, 10, 68, 97, "preview");
  drawing_color_on(keys);
  for (int r = 0; r < 6; r++) {
    int pos = 0;

    for (int k = 0; main_keys[r][k] != 0; k++) {
      int w = abs(main_keys[r][k]);
      int start = (pos * 3 + 2) / 4;
      int end = ((pos + w) * 3 + 2) / 4;

      if (main_keys[r][k] > 0) {
        for (int x = start; x < end - 1; x++) {
          mvaddstr(state.origin_y + 10 + r, state.origin_x + left + x, "▆");
        }
      }
      pos += w;
    }
    for (int c = 0; c < 3; c++) {
      if (nav_keys[r] & (1 << c)) {
        mvaddstr(state.origin_y + 10 + r, state.origin_x + left + 47 + c * 3, "▆▆");
      }
    }
  }
  drawing_color_off();
  drawing_color_on(logo);
  mvaddstr(state.origin_y + 9, state.origin_x + 31, "◆ G PRO");
  drawing_color_off();
}

// Repaints the whole screen from the current state.
void drawing_refresh(
  State state,
  const int *rgb,
  int row,
  int target,
  int live,
  const char *msg,
  int presets[8][3]
) {
  const char *targets[] = {"keys + logo", "keys", "logo"};

  erase();
  state.origin_y = LINES > 27 ? (LINES - 27) / 2 : 0;
  state.origin_x = COLS > 70 ? (COLS - 70) / 2 : 0;
  if (LINES < 27 || COLS < 70) {
    mvprintw(0, 0, "terminal too small: need 70x27");
    refresh();
    return;
  }

  attron(A_BOLD);
  mvaddstr(state.origin_y + 0, state.origin_x + 2, "kt-gpro");
  drawing_color_off();
  drawing_color_on(drawing_cube(rgb));
  mvprintw(state.origin_y + 0, state.origin_x + 58, "███ #%02x%02x%02x", rgb[0], rgb[1], rgb[2]);
  drawing_color_off();
  drawing_sliders(state, rgb, row);
  drawing_keyboard(state, rgb, target);

  drawing_box_panel(state, 18, 1, 4, 44, 65, "presets");
  for (int i = 0; i < 8; i++) {
    drawing_color_on(drawing_cube(presets[i]));
    mvaddstr(state.origin_y + 19, state.origin_x + 4 + i * 5, "██");
    drawing_color_off();
    mvprintw(state.origin_y + 20, state.origin_x + 4 + i * 5, "%d", i + 1);
  }

  drawing_box_panel(state, 18, 45, 4, 24, 131, "state");
  mvprintw(state.origin_y + 19, state.origin_x + 47, "target  %s", targets[target]);
  mvprintw(state.origin_y + 20, state.origin_x + 47, "live    %s", live ? "on" : "off");

  drawing_box_panel(state, 22, 1, 4, 68, 240, "keys");
  mvaddstr(state.origin_y + 23, state.origin_x + 3, "↑↓ channel   ←→ ±1   PgUp/PgDn ±16   1-8 preset   # hex");
  mvaddstr(state.origin_y + 24, state.origin_x + 3, "enter apply   t target   l live   q quit");
  drawing_color_on(strcmp(msg, "sent") == 0 ? 82 : 214);
  mvprintw(state.origin_y + 26, state.origin_x + 2, "%s", msg);
  drawing_color_off();
  refresh();
}
