/*
 *
 * This is only for investigation purpose on how
 * the keyboard keystrokes works in Linux.
 *
 * This is not included on the main program.
 *
 * */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <linux/input.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include "../utils/utils.h"

int main() {
  system("clear");
  new_line(2);

  int file_descriptor = open("/dev/input/event5", O_RDONLY);
  if (file_descriptor == -1) {
    perror("Failed to open input device.");
    return 1;
  }

  for (;;) {
    struct input_event event;
    ssize_t n = read(file_descriptor, &event, sizeof(event));

    if (n == -1) {
      if (errno == EINTR) {
        continue;
      } else {
        perror("Failed to read input event.");
        break;
      }
    }

    if (n != (ssize_t)sizeof(event)) {
      fprintf(stderr, "Short read: got %zd bytes.\n", n);
      break;
    }

    new_line(1);
    printf(
        "Event: time %ld.%06ld, type %u, code %u, value %d \n",
        (long)event.input_event_sec,
        (long)event.input_event_usec,
        (unsigned)event.type,
        (unsigned)event.code,
        event.value
    );
  }

  close(file_descriptor);

  new_line(2);
  return 0;
}
