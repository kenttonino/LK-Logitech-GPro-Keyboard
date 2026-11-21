#include <ncurses.h>

int main(void) {
  initscr();
  printw("Welcome to kt-gproctl World! \n");
  refresh();
  getch();
  endwin();
  return 0;
}
