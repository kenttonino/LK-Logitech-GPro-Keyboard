#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

// Find where the state file lives and create a folder if its missing.
void state_path(char *out, size_t n) {
  const char *xdg = getenv("XDG_STATE_HOME");
  const char *home = getenv("HOME");
  char dir[512];

  if (xdg && xdg[0] == '/') {
    snprintf(dir, sizeof dir, "%s", xdg);
  } else {
    snprintf(dir, sizeof dir, "%s/.local", home ? home : ".");
    mkdir(dir, 0700);
    strncat(dir, "/state", sizeof dir - strlen(dir) - 1);
  }

  mkdir(dir, 0700);
  strncat(dir, "/gpro-rgb", sizeof dir - strlen(dir) - 1);
  mkdir(dir, 0700);
  snprintf(out, n, "%s/state", dir);
}

// Write on the state file.
void state_save(const int *rgb, int target) {
  char path[600];
  state_path(path, sizeof path);
  FILE *f = fopen(path, "w");
  if (!f) {
    return;
  }

  fprintf(f, "%02x%02x%02x %d\n", rgb[0], rgb[1], rgb[2], target);
  fclose(f);
}

// Restore the last state when the program start.
void state_load(int *rgb, int *target) {
  char path[600];
  unsigned r, g, b;
  int t;

  state_path(path, sizeof path);
  FILE *f = fopen(path, "r");
  if (!f) {
    return;
  }

  if (fscanf(f, "%2x%2x%2x %d", &r, &g, &b, &t) == 4 && t >= 0 && t <= 2) {
    rgb[0] = r;
    rgb[1] = g;
    rgb[2] = b;
    *target = t;
  }

  fclose(f);
}
