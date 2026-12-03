#include <stdarg.h>
#include <stddef.h>
#include "logger.h"
#include "drivers/video/console.h"
#include "drivers/video/fb.h"

log_level_t log_level;
int logger_initialized = 0;

int logger_init(log_level_t level) {
  log_level = level;
  logger_initialized = 1;

  return logger_initialized;
}

int klogf(const char *id, const log_level_t level, const char *str, ...) {
  if (!logger_initialized || str == NULL) {
    return -1;
  }

  if (level < log_level) {
    return 0;
  }

  va_list args;
  va_start(args, str);

  switch (level) {
  case TRACE:
    set_colour(0x777777, get_bg_colour());
    kprintf("  TRACE | ");
    break;
  case DEBUG:
    set_colour(0x3D48E3, get_bg_colour());
    kprintf("  DEBUG | ");
    break;
  case INFO:
    set_colour(0xFFFFFF, get_bg_colour());
    kprintf("   INFO | ");
    break;
  case WARN:
    set_colour(0xF58E3B, get_bg_colour());
    kprintf("   WARN | ");
    break;
  case ERROR:
    set_colour(0xFF5959, get_bg_colour());
    kprintf("  ERROR | ");
    break;
  case FATAL:
    set_colour(0xFF0000, get_bg_colour());
    kprintf("  FATAL | ");
    break;
  case PANIC:
    set_colour(0x000000, get_bg_colour());
    kprintf("! PANIC | ");
    break;

  }

  kprintf("%s | ", id);

  int count = kvprintf(str, args);
  kprintf("\n");

  va_end(args);
  
  if (level == PANIC) {
    reset_colour();
    set_colour(0xFF0000, get_bg_colour());
    kprintf("Panic handling not implemented yet, simply halting.\n");
  }

  reset_colour();
  return count;
}
