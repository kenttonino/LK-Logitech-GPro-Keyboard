#include <ncurses.h>

int main(void) {
  initscr();
  printw("Welcome to kt-gpro World! \n");
  refresh();
  getch();
  endwin();
  return 0;
}
