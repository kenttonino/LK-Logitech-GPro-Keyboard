// Picks the on-screen color for the TUI.
// Converts and RGB color into the closes of the terminals 256 colors so TUI can show a preview.
int drawing_cube(const int *rgb) {
  return 16 + 36 * ((rgb[0] * 5 + 127) / 255) + 6 * ((rgb[1] * 5 + 127) / 255) + (rgb[2] * 5 + 127) / 255;
}
