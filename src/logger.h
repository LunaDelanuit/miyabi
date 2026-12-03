#ifndef LOGGER_H
#define LOGGER_H

typedef enum {
  TRACE,
  DEBUG,
  INFO,
  WARN,
  ERROR,
  FATAL,
  PANIC
} log_level_t;

int logger_init(log_level_t level);
int klogf(const char *id, const log_level_t, const char *str, ...);

#endif
