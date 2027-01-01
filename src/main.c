#define _DEFAULT_SOURCE  /* exposes usleep under -std=c99 */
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

static int has_long_report(int fd)
{
  int size = 0;
  struct hidraw_report_descriptor desc;

  if (ioctl(fd, HIDIOCGRDESCSIZE, &size) < 0)
    return 0;
  desc.size = size;
  if (ioctl(fd, HIDIOCGRDESC, &desc) < 0)
    return 0;
  for (int i = 0; i + 1 < size; i++)
    if (desc.value[i] == 0x85 && desc.value[i + 1] == 0x11)
      return 1;
  return 0;
}

static int open_keyboard(void)
{
  char path[32];

  for (int i = 0; i < 64; i++) {
    struct hidraw_devinfo info;

    snprintf(path, sizeof path, "/dev/hidraw%d", i);
    int fd = open(path, O_RDWR);
    if (fd < 0)
      continue;
    if (ioctl(fd, HIDIOCGRAWINFO, &info) == 0 &&
        (unsigned short)info.vendor == 0x046d &&
        (unsigned short)info.product == 0xc339 &&
        has_long_report(fd))
      return fd;
    close(fd);
  }
  return -1;
}

/* part: 0 = keys, 1 = logo */
static int set_color(int fd, int part, const int *rgb)
{
  unsigned char p[20] = {0x11, 0xff, 0x0d, 0x3c};

  p[4] = part;
  p[5] = 0x01;
  p[6] = rgb[0];
  p[7] = rgb[1];
  p[8] = rgb[2];
  p[14] = 0x64;
  return write(fd, p, sizeof p) == (ssize_t)sizeof p;
}

static const char *apply(const int *rgb, int target)
{
  int fd = open_keyboard();
  int ok = 1;

  if (fd < 0)
    return "keyboard not found, or no permission";
  if (target != 2)
    ok = set_color(fd, 0, rgb);
  if (target != 1) {
    usleep(10000);
    ok = set_color(fd, 1, rgb) && ok;
  }
  const char *msg = ok ? "sent" : strerror(errno);
  close(fd);
  return msg;
}

/* nearest entry in the xterm 6x6x6 color cube */
static int cube(const int *rgb)
{
  return 16 + 36 * ((rgb[0] * 5 + 127) / 255)
            + 6 * ((rgb[1] * 5 + 127) / 255)
            + (rgb[2] * 5 + 127) / 255;
}

/* foreground color n on black; pair number equals color number */
static void color_on(int n)
{
  if (has_colors() && COLORS >= 256) {
    init_pair(n, n, COLOR_BLACK);
    attron(COLOR_PAIR(n));
  }
}

static void color_off(void)
{
  attrset(A_NORMAL);
}

/* top-left corner of the 70x27 layout, recomputed on every redraw */
static int oy, ox;

static void box_panel(int y, int x, int h, int w, int color, const char *title)
{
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

static void draw_sliders(const int *rgb, int row)
{
  const char *names[] = {"R", "G", "B"};

  box_panel(1, 1, 7, 68, 67, "color");
  for (int i = 0; i < 3; i++) {
    if (i == row)
      attron(A_REVERSE | A_BOLD);
    mvprintw(oy + 3 + i, ox + 4, " %s ", names[i]);
    color_off();
    move(oy + 3 + i, ox + 9);
    for (int j = 0; j < 48; j++) {
      int level = j * 255 / 47;
      int c[3] = {0, 0, 0};

      c[i] = level < 60 ? 60 : level;  /* keep the dim end visible */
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

static void draw_keyboard(const int *rgb, int target)
{
  /* each digit is a key width in cells; a space is a gap */
  const char *rows[] = {
    "3 3333 3333 3333  333",
    "3333333333333 6   333",
    "433333333333 35   333",
    "53333333333 3 6",
    "6 333333333 3 8    3 ",
    "444 K 4444        333"
  };
  int keys = target == 2 ? 240 : cube(rgb);
  int logo = target == 1 ? 240 : cube(rgb);

  box_panel(8, 1, 10, 68, 97, "preview");
  for (int r = 0; r < 6; r++) {
    int x = 6;

    for (const char *p = rows[r]; *p; p++) {
      if (*p == ' ') {
        x += 1;
        continue;
      }
      int w = *p == 'K' ? 18 : *p - '0';

      color_on(keys);
      for (int i = 0; i < w - 1; i++)
        mvaddstr(oy + 10 + r, ox + x + i, "▆");
      color_off();
      x += w;
    }
  }
  color_on(logo);
  mvaddstr(oy + 9, ox + 31, "◆ G PRO");
  color_off();
}

static void draw(const int *rgb, int row, int target, int live, const char *msg)
{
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

static const char *read_hex(int *rgb)
{
  char buf[7] = "";

  mvaddstr(oy + 0, ox + 14, "hex: #");
  echo();
  curs_set(1);
  getnstr(buf, 6);
  noecho();
  curs_set(0);
  if (strlen(buf) != 6 || strspn(buf, "0123456789abcdefABCDEF") != 6)
    return "invalid hex, expected RRGGBB";
  long v = strtol(buf, NULL, 16);
  rgb[0] = (v >> 16) & 0xff;
  rgb[1] = (v >> 8) & 0xff;
  rgb[2] = v & 0xff;
  return "";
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

  while (ch != 'q') {
    int old[3] = {rgb[0], rgb[1], rgb[2]};
    int old_target = target;
    int step = 0;
    int send = 0;

    draw(rgb, row, target, live, msg);
    ch = getch();
    if (ch == KEY_UP)
      row = (row + 2) % 3;
    else if (ch == KEY_DOWN)
      row = (row + 1) % 3;
    else if (ch == KEY_LEFT)
      step = -1;
    else if (ch == KEY_RIGHT)
      step = 1;
    else if (ch == KEY_NPAGE)
      step = -16;
    else if (ch == KEY_PPAGE)
      step = 16;
    else if (ch >= '1' && ch <= '8')
      memcpy(rgb, presets[ch - '1'], sizeof rgb);
    else if (ch == '#')
      msg = read_hex(rgb);
    else if (ch == 't')
      target = (target + 1) % 3;
    else if (ch == 'l') {
      live = !live;
      send = live;
    } else if (ch == '\n' || ch == KEY_ENTER)
      send = 1;

    rgb[row] += step;
    if (rgb[row] < 0)
      rgb[row] = 0;
    if (rgb[row] > 255)
      rgb[row] = 255;
    if (live && (memcmp(old, rgb, sizeof rgb) != 0 || old_target != target))
      send = 1;
    if (send)
      msg = apply(rgb, target);
  }
  endwin();
  return 0;
}
