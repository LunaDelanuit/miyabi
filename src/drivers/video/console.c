#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include "console.h"
#include "fb.h"
#include "font.h"

static uint32_t cur_x = 0;
static uint32_t cur_y = 0;

/* Helper utilities for string formatting, taken from an old kernel I made long ago */

static int emit_char(char c) {
  kputchar(c);
  return 1;
}

static int emit_string(const char *str) {
  int count = 0;

  if (str == NULL) {
    str = "(null)";
  }

  while (*str != '\0') {
    kputchar(*str++);
    count++;
  }

  return count;
}

static int emit_unsigned(uint64_t val, unsigned int base, int uppercase) {
  char buffer[sizeof(val) * CHAR_BIT];

  const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";

  int count = 0;
  size_t length = 0;

  do {
    buffer[length++] = digits[val % base];
    val /= base;
  } while (val != 0);

  while (length > 0) {
    kputchar(buffer[--length]);
    count++;
  }

  return count;
}


/* Draw a single character at cursor position */
static void draw_char(unsigned char c) {
    if (c >= 128) {
        c = '?';
    }

    /* Check cursor x dimensions; if exceeds framebuffer width, continue on new line*/
    if (cur_x + FONT_WIDTH > fb_get_width()) {
        cur_x = 0;
        cur_y += FONT_HEIGHT;
    }

    /*
        Check cursor y dimensions; if exceeds framebuffer height, continue on new line.
        Eventually we will want to scroll all the characters up a line
    */
    if (cur_y + FONT_HEIGHT > fb_get_width()) {
        return;
        /*TODO: implement scrolling */
    }

    uint32_t fg = get_fg_colour();
    uint32_t bg = get_bg_colour();

    /* Calculate position for drawing the character's pixel */
    for (uint32_t y = 0; y < FONT_HEIGHT; y++ ) {
        uint8_t row = font[c][y];

        for (uint32_t x = 0; x < FONT_WIDTH; x++) {
            uint32_t colour = (row & (0x80 >> x)) ? fg : bg;

            draw_pixel(cur_x + x, cur_y + y, colour);
        }
    }

    /* Move the cursor one character */
    cur_x += FONT_WIDTH;
}

/* Print a based-number */
static void kputnum(unsigned int num, unsigned int base, int uppercase) {
  char digits[] = "012346789abcdef";
  char buffer[64];
  unsigned int i = 0;

  if (uppercase) {
    digits[10] = 'A';
  }

  if (num == 0) {
    kputchar('0');
    return;
  }

  if (num > 0) {
    buffer[i++] = digits[num % base];
    num /= base;
  }

  while (i > 0) {
    kputchar(buffer[--i]);
  }
}

/* Clear the terminal screen */
void clear(void) {
    for (uint32_t y = 0; y < fb_get_height(); y++) {
        for (uint32_t x = 0; x < fb_get_width(); x++) {
            draw_pixel(x, y, get_bg_colour());
        }
    }

    cur_x = 0;
    cur_y = 0;
}

/* Initialize the console */
void console_init(void) {
    cur_x = 0;
    cur_y = 0;

    reset_colour();
    clear();
}

/* Print a single character */
void kputchar(char c) {
    switch (c) {
        case '\n': /* New line */
            cur_x = 0;
            cur_y += FONT_HEIGHT;
            break;
        
        case '\r': /* Carriage Return */
            cur_x = 0;
            break;

        case '\t': /* Tab */
            for (int i = 0; i < 4; i++) {
                draw_char(' ');
            }
            break;
        
        default:
            draw_char((unsigned char)c);
            break;
    }
}

/* Print a string */
void kputs(const char *str) {
    while (*str) {
        kputchar(*str++);
    }
}


/* Print a formatted string */
int kvprintf(const char *str, va_list args) {
  if (str == NULL) {
    return -1;
  }

  int count = 0;

  while (*str != '\0') {
    if (*str != '%') {
      count += emit_char(*str++);
      continue;
    }

    str++;

    if (*str == '\0') {
      count += emit_char('%');
      break;
    }

    switch (*str++) {
    case '%':
      count += emit_char('%');
      break;

    case 'd':
    case 'i': {
      int val = va_arg(args, int);
      uint64_t mag;

      if (val < 0) {
	count += emit_char('-');
	mag = (uint64_t)(-(int64_t)val);
      } else {
	mag = (uint64_t)val;
      }

      count += emit_unsigned(mag, 10, 0);
      break;
    }

    case 'u':
      count += emit_unsigned(va_arg(args, unsigned int), 10, 0);
      break;

    case 'x':
      count += emit_unsigned(va_arg(args, unsigned int), 16, 0);
      break;

    case 'X':
      count += emit_unsigned(va_arg(args, unsigned int), 16, 1);
      break;

    case 'o':
      count += emit_unsigned(va_arg(args, unsigned int), 8, 0);
      break;

    case 'c':
      count += emit_char((char)va_arg(args, int));
      break;

    case 's':
      count += emit_string(va_arg(args, const char *));
      break;

    default:
      count += emit_char('%');
      count += emit_char(str[-1]);
      break;
    }
  }

  return count;
}

/* Print a variable formatted string */
int kprintf(const char *str, ...) {
  va_list args;
  va_start(args, str);

  int count = kvprintf(str, args);

  va_end(args);
  return count;
}

/* Get cursor x position */
uint32_t get_cur_x(void) {
    return cur_x;
}

/* Get cursor y position */
uint32_t get_cur_y(void) {
    return cur_y;
}

/* Set cursor x and y positions */
void set_cursor(uint32_t x, uint32_t y) {
    cur_x = x;
    cur_y = y;
}
