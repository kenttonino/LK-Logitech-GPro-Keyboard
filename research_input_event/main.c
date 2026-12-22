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
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include "../utils/utils.h"

int main(int argc, char** argv) {
  system("clear");
  new_line(2);

  // Pass the input event.
  // E.g. --event=event5
  if (argc == 1) {
    perror("Missing --event flag. Its required.");
    new_line(1);
    return 1;
  }

  // Make sure a event value is passed.
  if (strcmp(argv[1], "--event=") == 0) {
    perror("Missing event value.");
    new_line(1);
    return 1;
  }

  // Get the event value.
  char* event_value = argv[1];
  memmove(event_value, event_value+8, strlen(event_value));

  // Read the device name.
  char* event_name = malloc(sizeof(char) * 1000);
  sprintf(event_value, "/sys/class/input/%s/device/name", event_value);
  new_line(1);

  // Read the input event of keyboard.
  char* input_event_path = malloc(sizeof(char) * 1000);
  sprintf(input_event_path, "/dev/input/%s", event_value);
  int file_descriptor = open(input_event_path, O_RDONLY);
  if (file_descriptor == -1) {
    perror("Failed to open input device.");
    return 1;
  }

  for (;;) {
    struct input_event event;
    new_line(1);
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
    printf("Input Event Type: %u", (unsigned)event.type);
    new_line(1);
    printf("Input Event Code: %u", (unsigned)event.code);
    new_line(1);
    printf("Input Event Value: %d", event.value);
    new_line(1);
    printf("---------------------------------------------");
  }

  free(event_value);
  free(input_event_path);
  close(file_descriptor);

  new_line(2);
  return 0;
}
