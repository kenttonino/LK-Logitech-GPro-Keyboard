#include <linux/hidraw.h>
#include <sys/ioctl.h>

// Check if the hidraw node exposed report ID 0x11.
int find_hidraw_node(int file_descriptor) {
  int report_descriptor_size = 0;
  struct hidraw_report_descriptor desc;

  if (ioctl(file_descriptor, HIDIOCGRDESCSIZE, &report_descriptor_size) < 0) {
    return 0;
  }

  desc.size = report_descriptor_size;
  if (ioctl(file_descriptor, HIDIOCGRDESC, &desc) < 0) {
    return 0;
  }

  for (int i = 0; i + 1 < report_descriptor_size; i++) {
    if (desc.value[i] == 0x85 && desc.value[i + 1] == 0x11) {
      return 1;
    }
  }

  return 0;
}
