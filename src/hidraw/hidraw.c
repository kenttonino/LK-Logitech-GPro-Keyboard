#include <fcntl.h>
#include <linux/hidraw.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

// Check if the hidraw node exposed report ID 0x11.
// 0x11 -> The long report of Logitech's HID++ protocol.
int hidraw_find_node(int file_descriptor) {
  int report_descriptor_size = 0;
  struct hidraw_report_descriptor report_descriptor;

  if (ioctl(file_descriptor, HIDIOCGRDESCSIZE, &report_descriptor_size) < 0) {
    return 0;
  }

  report_descriptor.size = report_descriptor_size;
  if (ioctl(file_descriptor, HIDIOCGRDESC, &report_descriptor) < 0) {
    return 0;
  }

  for (int i = 0; i + 1 < report_descriptor_size; i++) {
    if (report_descriptor.value[i] == 0x85 && report_descriptor.value[i + 1] == 0x11) {
      return 1;
    }
  }

  return 0;
}

// Scans the "/dev/hidraw0" through "/dev/hidraw63" and returns an open file descriptor for the first one that is a GPro with report ID 0x11.
int hidraw_open_keyboard(void) {
  char path[32];

  for (int i = 0; i < 64; i++) {
    struct hidraw_devinfo device_info;

    snprintf(path, sizeof path, "/dev/hidraw%d", i);
    int file_descriptor = open(path, O_RDWR);
    if (file_descriptor < 0) {
      continue;
    }

    if (
      ioctl(file_descriptor, HIDIOCGRAWINFO, &device_info) == 0 &&
      (unsigned short)device_info.vendor == 0x046d &&
      (unsigned short)device_info.product == 0xc339 &&
      hidraw_find_node(file_descriptor)
    ) {
      return file_descriptor;
    }

    close(file_descriptor);
  }

  return -1;
}
