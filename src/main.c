#define _DEFAULT_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <linux/hidraw.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <sys/stat.h>
#include "./hidraw/hidraw.h"

static int open_keyboard(void) {
  char path[32];

  for (int i = 0; i < 64; i++) {
    struct hidraw_devinfo info;

    snprintf(path, sizeof path, "/dev/hidraw%d", i);
    int fd = open(path, O_RDWR);
    if (fd < 0) {
      continue;
    }

    if (
      ioctl(fd, HIDIOCGRAWINFO, &info) == 0 &&
      (unsigned short)info.vendor == 0x046d &&
      (unsigned short)info.product == 0xc339 &&
      find_hidraw_node(fd)
    ) {
      return fd;
    }

    close(fd);
  }

  return -1;
}

/* part: 0 = keys, 1 = logo */
static int set_color(int fd, int part, const int *rgb) {
  unsigned char p[20] = {0x11, 0xff, 0x0d, 0x3c};

  p[4] = part;
  p[5] = 0x01;
  p[6] = rgb[0];
  p[7] = rgb[1];
  p[8] = rgb[2];
  p[14] = 0x64;
  return write(fd, p, sizeof p) == (ssize_t)sizeof p;
}

static const char *apply(const int *rgb, int target) {
  int fd = open_keyboard();
  int ok = 1;

  if (fd < 0) {
    return "keyboard not found, or no permission";
  }

  if (target != 2) {
    ok = set_color(fd, 0, rgb);
  }

  if (target != 1) {
    usleep(10000);
    ok = set_color(fd, 1, rgb) && ok;
  }

  const char *msg = ok ? "sent" : strerror(errno);
  close(fd);
  return msg;
}

static int cube(const int *rgb) {
  return 16 + 36 * ((rgb[0] * 5 + 127) / 255) + 6 * ((rgb[1] * 5 + 127) / 255) + (rgb[2] * 5 + 127) / 255;
}

static void color_on(int n) {
  if (has_colors() && COLORS >= 256) {
    init_pair(n, n, COLOR_BLACK);
    attron(COLOR_PAIR(n));
  }
}

static void color_off(void) {
  attrset(A_NORMAL);
}

static int oy, ox;

static void box_panel(int y, int x, int h, int w, int color, const char *title) {
  color_on(color);
  mvaddstr(oy + y, ox + x, "╭");
  mvaddstr(oy + y, ox + x + w - 1, "╮");
  mvaddstr(oy + y + h - 1, ox + x, "╰");
  mvaddstr(oy + y + h - 1, ox + x + w - 1, "╯");
  for (int i = 1; i < w - 1; i++) {
    mvaddstr(oy + y, ox + x + i, "─");
    mvaddstr(oy + y + h - 1, ox + x + i, "─");
  }

  for (int i = 1; i < h - 1; i++) {
    mvaddstr(oy + y + i, ox + x, "│");
    mvaddstr(oy + y + i, ox + x + w - 1, "│");
  }

  color_off();
  attron(A_BOLD);
  mvprintw(oy + y, ox + x + 2, " %s ", title);
  color_off();
}

static const int presets[8][3] = {
  {255, 0, 0}, {255, 96, 0}, {255, 200, 0}, {0, 255, 0},
  {0, 255, 255}, {0, 64, 255}, {160, 0, 255}, {255, 255, 255}
};

static void draw_sliders(const int *rgb, int row) {
  const char *names[] = {"R", "G", "B"};

  box_panel(1, 1, 7, 68, 67, "color");
  for (int i = 0; i < 3; i++) {
    if (i == row) {
      attron(A_REVERSE | A_BOLD);
    }

    mvprintw(oy + 3 + i, ox + 4, " %s ", names[i]);
    color_off();
    move(oy + 3 + i, ox + 9);
    for (int j = 0; j < 48; j++) {
      int level = j * 255 / 47;
      int c[3] = {0, 0, 0};

      c[i] = level < 60 ? 60 : level;
      if (j < (rgb[i] * 48 + 127) / 255) {
        color_on(cube(c));
        addstr("■");
      } else {
        color_on(238);
        addstr("·");
      }

      color_off();
    }

    printw("  %3d", rgb[i]);
  }
}

static void draw_keyboard(const int *rgb, int target) {
  static const int main_keys[6][18] = {
    {4, -4, 4, 4, 4, 4, -2, 4, 4, 4, 4, -2, 4, 4, 4, 4},
    {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 8},
    {6, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 6},
    {7, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 9},
    {9, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 11},
    {5, 5, 5, 25, 5, 5, 5, 5}
  };
  /* nav cluster and arrows, one bit per column (bit 0 = left) */
  static const int nav_keys[6] = {7, 7, 7, 0, 2, 7};
  int keys = target == 2 ? 240 : cube(rgb);
  int logo = target == 1 ? 240 : cube(rgb);
  int left = 7;

  box_panel(8, 1, 10, 68, 97, "preview");
  color_on(keys);
  for (int r = 0; r < 6; r++) {
    int pos = 0;

    for (int k = 0; main_keys[r][k] != 0; k++) {
      int w = abs(main_keys[r][k]);
      int start = (pos * 3 + 2) / 4;
      int end = ((pos + w) * 3 + 2) / 4;

      if (main_keys[r][k] > 0)
        for (int x = start; x < end - 1; x++)
          mvaddstr(oy + 10 + r, ox + left + x, "▆");
      pos += w;
    }
    for (int c = 0; c < 3; c++)
      if (nav_keys[r] & (1 << c))
        mvaddstr(oy + 10 + r, ox + left + 47 + c * 3, "▆▆");
  }
  color_off();
  color_on(logo);
  mvaddstr(oy + 9, ox + 31, "◆ G PRO");
  color_off();
}

static void draw(const int *rgb, int row, int target, int live, const char *msg) {
  const char *targets[] = {"keys + logo", "keys", "logo"};

  erase();
  oy = LINES > 27 ? (LINES - 27) / 2 : 0;
  ox = COLS > 70 ? (COLS - 70) / 2 : 0;
  if (LINES < 27 || COLS < 70) {
    mvprintw(0, 0, "terminal too small: need 70x27");
    refresh();
    return;
  }

  attron(A_BOLD);
  mvaddstr(oy + 0, ox + 2, "gpro-rgb");
  color_off();
  color_on(cube(rgb));
  mvprintw(oy + 0, ox + 58, "███ #%02x%02x%02x", rgb[0], rgb[1], rgb[2]);
  color_off();
  draw_sliders(rgb, row);
  draw_keyboard(rgb, target);

  box_panel(18, 1, 4, 44, 65, "presets");
  for (int i = 0; i < 8; i++) {
    color_on(cube(presets[i]));
    mvaddstr(oy + 19, ox + 4 + i * 5, "██");
    color_off();
    mvprintw(oy + 20, ox + 4 + i * 5, "%d", i + 1);
  }

  box_panel(18, 45, 4, 24, 131, "state");
  mvprintw(oy + 19, ox + 47, "target  %s", targets[target]);
  mvprintw(oy + 20, ox + 47, "live    %s", live ? "on" : "off");

  box_panel(22, 1, 4, 68, 240, "keys");
  mvaddstr(oy + 23, ox + 3, "↑↓ channel   ←→ ±1   PgUp/PgDn ±16   1-8 preset   # hex");
  mvaddstr(oy + 24, ox + 3, "enter apply   t target   l live   q quit");
  color_on(strcmp(msg, "sent") == 0 ? 82 : 214);
  mvprintw(oy + 26, ox + 2, "%s", msg);
  color_off();
  refresh();
}

static const char *read_hex(int *rgb) {
  char buf[7] = "";

  mvaddstr(oy + 0, ox + 14, "hex: #");
  echo();
  curs_set(1);
  getnstr(buf, 6);
  noecho();
  curs_set(0);
  if (strlen(buf) != 6 || strspn(buf, "0123456789abcdefABCDEF") != 6) {
    return "invalid hex, expected RRGGBB";
  }

  long v = strtol(buf, NULL, 16);
  rgb[0] = (v >> 16) & 0xff;
  rgb[1] = (v >> 8) & 0xff;
  rgb[2] = v & 0xff;
  return "";
}

static void state_path(char *out, size_t n)
{
  const char *xdg = getenv("XDG_STATE_HOME");
  const char *home = getenv("HOME");
  char dir[512];

  if (xdg && xdg[0] == '/')
    snprintf(dir, sizeof dir, "%s", xdg);
  else {
    snprintf(dir, sizeof dir, "%s/.local", home ? home : ".");
    mkdir(dir, 0700);
    strncat(dir, "/state", sizeof dir - strlen(dir) - 1);
  }
  mkdir(dir, 0700);
  strncat(dir, "/gpro-rgb", sizeof dir - strlen(dir) - 1);
  mkdir(dir, 0700);
  snprintf(out, n, "%s/state", dir);
}

static void save_state(const int *rgb, int target)
{
  char path[600];

  state_path(path, sizeof path);
  FILE *f = fopen(path, "w");
  if (!f)
    return;
  fprintf(f, "%02x%02x%02x %d\n", rgb[0], rgb[1], rgb[2], target);
  fclose(f);
}

static void load_state(int *rgb, int *target)
{
  char path[600];
  unsigned r, g, b;
  int t;

  state_path(path, sizeof path);
  FILE *f = fopen(path, "r");
  if (!f)
    return;
  if (fscanf(f, "%2x%2x%2x %d", &r, &g, &b, &t) == 4 && t >= 0 && t <= 2) {
    rgb[0] = r;
    rgb[1] = g;
    rgb[2] = b;
    *target = t;
  }
  fclose(f);
}

int main(void)
{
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

  load_state(rgb, &target);

  while (ch != 'q') {
    int old[3] = {rgb[0], rgb[1], rgb[2]};
    int old_target = target;
    int step = 0;
    int send = 0;

    draw(rgb, row, target, live, msg);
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
      msg = read_hex(rgb);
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
      msg = apply(rgb, target);
      if (strcmp(msg, "sent") == 0) {
        save_state(rgb, target);
      }
    }
  }

  endwin();
  return 0;
}
