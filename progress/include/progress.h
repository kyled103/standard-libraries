#ifndef PROGRESS_H
#define PROGRESS_H

#include <stdint.h>
#include <stdio.h>

// Change Log
// Version  | DATE      | UPDATE
// 1.0        12/15/26    Initial Version
//
// Flags
#define PROGRESS_COUNT 0x1
#define PROGRESS_PERCENT 0x2
#define PROGRESS_TIMER 0x4

// Error Codes
#define PROGRESS_ERROR_SUCCESS 0x0

typedef struct progress_s *PROGRESS;

PROGRESS progress_create(FILE *fd, uint32_t width, uint32_t max_value,
                         uint32_t flags);
uint32_t progress_destroy(PROGRESS *progress);

void progress_show_cursor();
void progress_hide_cursor();

void progress_start_timer(PROGRESS progress);
uint32_t progress_draw(PROGRESS progress, uint32_t value);

#endif
