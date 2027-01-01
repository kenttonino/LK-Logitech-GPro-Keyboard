#include <errno.h>
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../hidraw/hidraw.h"
#include "../types/types.h"

// Sets one part of the keyboard to a solid color.
// This builds the 20-byte command and sends it through file_descriptor.
int keyboard_set_color(int file_descriptor, int lighting_zone, const int *rgb) {
  unsigned char packet[20] = { 0x11, 0xff, 0x0d, 0x3c };

  packet[4] = lighting_zone;
  packet[5] = 0x01;
  packet[6] = rgb[0];
  packet[7] = rgb[1];
  packet[8] = rgb[2];
  packet[14] = 0x64;
  return write(file_descriptor, packet, sizeof packet) == (ssize_t)sizeof packet;
}

extern const char *keyboard_apply(int *rgb, int target_zone) {
  int file_descriptor = hidraw_open_keyboard();
  int ok = 1;

  if (file_descriptor < 0) {
    return "keyboard not found, or no permission";
  }

  if (target_zone != 2) {
    ok = keyboard_set_color(file_descriptor, 0, rgb);
  }

  if (target_zone != 1) {
    usleep(10000);
    ok = keyboard_set_color(file_descriptor, 1, rgb) && ok;
  }

  const char *message = ok ? "sent" : strerror(errno);
  close(file_descriptor);
  return message;
}

const char *keyboard_read_hex(State state, int *rgb) {
  char buf[7] = "";

  mvaddstr(state.origin_y + 0, state.origin_x + 14, "hex: #");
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
