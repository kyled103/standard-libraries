#include <windows.h>

#include <synchapi.h>

#include "../include/progress.h"

#define MAX 86

int main() {
  PROGRESS progress = progress_create(
      stdout, 30, MAX, PROGRESS_COUNT | PROGRESS_PERCENT | PROGRESS_TIMER);

  progress_hide_cursor();
  progress_start_timer(progress);
  for (int i = 0; i < MAX + 1; i++) {
    progress_draw(progress, i);
    Sleep(260);
  }
  progress_show_cursor();

  progress_destroy(&progress);
  return 0;
}
