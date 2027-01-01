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
  int rgb[3] = {255, 0, 0};
  int row = 0, target = 0, live = 0, ch = 0;
  const char *msg = "";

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

  while (ch != 'q') {
    int old[3] = {rgb[0], rgb[1], rgb[2]};
    int old_target = target;
    int step = 0;
    int send = 0;

    drawing_refresh(state, rgb, row, target, live, msg, (int (*)[3])presets);
    ch = getch();
    if (ch == KEY_UP) {
      row = (row + 2) % 3;
    } else if (ch == KEY_DOWN) {
      row = (row + 1) % 3;
    } else if (ch == KEY_LEFT) {
      step = -1;
    } else if (ch == KEY_RIGHT) {
      step = 1;
    } else if (ch == KEY_NPAGE) {
      step = -16;
    } else if (ch == KEY_PPAGE) {
      step = 16;
    } else if (ch >= '1' && ch <= '8') {
      memcpy(rgb, presets[ch - '1'], sizeof rgb);
    } else if (ch == '#') {
      msg = keyboard_read_hex(state, rgb);
    } else if (ch == 't') {
      target = (target + 1) % 3;
    } else if (ch == 'l') {
      live = !live;
      send = live;
    } else if (ch == '\n' || ch == KEY_ENTER) {
      send = 1;
    }

    rgb[row] += step;
    if (rgb[row] < 0) {
      rgb[row] = 0;
    }
    if (rgb[row] > 255) {
      rgb[row] = 255;
    }
    if (live && (memcmp(old, rgb, sizeof rgb) != 0 || old_target != target)) {
      send = 1;
    }
    if (send) {
      msg = keyboard_apply(rgb, target);
      if (strcmp(msg, "sent") == 0) {
        state_save(rgb, target);
      }
    }
  }

  endwin();
  return 0;
}
