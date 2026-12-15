#include <locale.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <wctype.h>

#include "../include/progress.h"

#define VERSION "1.0"

typedef struct progress_s {
  FILE *fd;
  uint32_t width;
  uint32_t max_value;
  uint32_t flags;
  time_t start_time;
} *PROGRESS;

static uint32_t progress_errno = PROGRESS_ERROR_SUCCESS;
static char errmsg[64] = {0};

static void signal_int(int sig);

PROGRESS progress_create(FILE *fd, uint32_t width, uint32_t max_value,
                         uint32_t flags) {
  setlocale(LC_CTYPE, "");
  PROGRESS progress = malloc(sizeof(struct progress_s));
  if (!progress)
    return NULL;

  progress->fd = fd;
  progress->width = width;
  progress->max_value = max_value;
  progress->flags = flags;
  progress->start_time = 0;

  signal(SIGINT, signal_int);

  progress_errno = PROGRESS_ERROR_SUCCESS;
  return progress;
}

uint32_t progress_destroy(PROGRESS *progress) {
  if (!progress || !*progress)
    return 0;

  free(*progress);
  *progress = NULL;

  progress_errno = PROGRESS_ERROR_SUCCESS;
  return 1;
}

void progress_show_cursor() { printf("\x1B[?25h"); }

void progress_hide_cursor() { printf("\x1B[?25l"); }

void progress_start_timer(PROGRESS progress) {
  if (!progress) {
    return;
  }

  time(&progress->start_time);
}

uint32_t progress_draw(PROGRESS progress, uint32_t value) {
  if (!progress) {
    return 0;
  }

  double percent = (double)value / progress->max_value;
  double cells = percent * progress->width;
  int fractal = (int)8 * (cells - (unsigned int)cells);
  wchar_t character = 0x2590 - fractal;
  time_t end_time;

  if (progress->flags & PROGRESS_TIMER)
    time(&end_time);

  fwprintf(progress->fd, L"\x1B[0E\u2502"); // Re)turn to Left Column
  fwprintf(progress->fd, L"\x1B[97;100m");  // Set FG and BG Colors

  for (int i = 0; i < (int)cells; i++) {
    fwprintf(progress->fd, L"\u2588"); // Print Full Block
  }
  if (fractal)
    fwprintf(progress->fd, L"%lc",
             character); // Print 1/8th Unit Block if neccesary

  fwprintf(progress->fd, L"\x1B[7m"); // Invert Colors
  for (int i = (int)cells + 1; i < progress->width; i++)
    fwprintf(progress->fd, L"\u2588"); // Print Full Block

  fwprintf(progress->fd, L"\x1B[0m"); // Reset Colors
  fwprintf(progress->fd, L"\x1B[0E"); // Return to Left Column
  fwprintf(progress->fd, L"\x1B[%dC\u2502",
           progress->width + 1);      // Move to Right Column
  fwprintf(progress->fd, L"\x1B[0K"); // Re)turn to Left Column

  if (progress->flags & PROGRESS_COUNT)
    fwprintf(progress->fd, L" %d/%d", value, progress->max_value);

  if (progress->flags & PROGRESS_PERCENT)
    fwprintf(progress->fd, L" %.02f%%",
             (float)value / progress->max_value * 100.0);

  if (progress->flags & PROGRESS_TIMER) {
    double diff = difftime(end_time, progress->start_time);
    double total_length = diff / percent;
    double remaining = total_length * (1 - percent);

    // double hours = remaining / 3600.0;
    // double minutes = ((int)hours - hours) * 60.0;
    // double seconds = ((int)minutes - minutes) * 60.0;
    double minutes = remaining / 60.0;
    double hours = minutes / 60.0;

    fwprintf(progress->fd, L" %02d:%02d:%02d remaining", (int)hours,
             (int)minutes % 60, (int)remaining % 60);
  }

  progress_errno = PROGRESS_ERROR_SUCCESS;
  return 1;
}

static void signal_int(int sig) {
  if (sig == SIGINT) {
    progress_show_cursor();
    exit(SIGINT);
  }
}
