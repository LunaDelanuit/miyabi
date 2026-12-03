#ifndef CONSOLE_H
#define CONSOLE_H

#include <stdint.h>
#include <stdarg.h>

__attribute__((deprecated("Not required as the framebuffer initialization already does enough")))
void console_init(void);

void clear(void);

void kputchar(char c);
void kputs(const char *str);
int kvprintf(const char *str, va_list args);
int kprintf(const char* str, ...);

void set_cursor(uint32_t x, uint32_t y);
uint32_t get_cur_x(void);
uint32_t get_cur_y(void);

#endif
