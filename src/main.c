#define _DEFAULT_SOURCE
#include <fcntl.h>
#include <locale.h>
#include <linux/hidraw.h>
#include <ncurses.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <sys/stat.h>
#include "./keyboard/keyboard.h"
#include "./drawing/drawing.h"
#include "./types/types.h"
#include "./state/state.h"

State state;

static const int presets[8][3] = {
  { 255, 0, 0 },
  { 255, 96, 0 },
  { 255, 200, 0 },
  { 0, 255, 0 },
  {0, 255, 255},
  {0, 64, 255},
  {160, 0, 255},
  {255, 255, 255}
};

int main(void) {
  // The color that will be edited.
  int rgb[3] = { 255, 0, 0 };
  // 0 = R || 1 = G || 2 = B
  int slider_row = 0;
  // 0 = keys and logo
  // 1 = keys
  // 2 = logo
  int target = 0;
  // 0 = off || 1 = immediate
  int live = 0;
  // Control keys.
  int key = 0;
  // sent || error
  const char *message = "";

  setlocale(LC_ALL, "");
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
  if (has_colors()) {
    start_color();
    assume_default_colors(COLOR_WHITE, COLOR_BLACK);
  }

  state_load(rgb, &target);

  while (key != 'q') {
    int old[3] = { rgb[0], rgb[1], rgb[2] };
    int old_target = target;
    int step = 0;
    int send = 0;

    drawing_refresh(state, rgb, slider_row, target, live, message, (int (*)[3])presets);
    key = getch();
    if (key == KEY_UP) {
      slider_row = (slider_row + 2) % 3;
    } else if (key == KEY_DOWN) {
      slider_row = (slider_row + 1) % 3;
    } else if (key == KEY_LEFT) {
      step = -1;
    } else if (key == KEY_RIGHT) {
      step = 1;
    } else if (key == KEY_NPAGE) {
      step = -16;
    } else if (key == KEY_PPAGE) {
      step = 16;
    } else if (key >= '1' && key <= '8') {
      memcpy(rgb, presets[key - '1'], sizeof rgb);
    } else if (key == '#') {
      message = keyboard_read_hex(state, rgb);
    } else if (key == 't') {
      target = (target + 1) % 3;
    } else if (key == 'l') {
      live = !live;
      send = live;
    } else if (key == '\n' || key == KEY_ENTER) {
      send = 1;
    }

    rgb[slider_row] += step;
    if (rgb[slider_row] < 0) {
      rgb[slider_row] = 0;
    }
    if (rgb[slider_row] > 255) {
      rgb[slider_row] = 255;
    }
    if (live && (memcmp(old, rgb, sizeof rgb) != 0 || old_target != target)) {
      send = 1;
    }
    if (send) {
      message = keyboard_apply(rgb, target);
      if (strcmp(message, "sent") == 0) {
        state_save(rgb, target);
      }
    }
  }

  endwin();
  return 0;
}
