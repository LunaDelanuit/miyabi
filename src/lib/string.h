#ifndef STRING_H
#define STRING_H

#include <stddef.h>

static inline size_t strlen(const char *str) {
  size_t len = 0;
  while (str[len] != '\0') {
    len++;
  }

  return len;
}

static inline int strcmp(const char *s1, const char *s2) {
  while (*s1 && (*s1 == *s2)) {
    s1++;
    s2++;
  }

  return (unsigned char)*s1 - (unsigned char)*s2;
}

static inline char *strcpy(char *dest, const char *src) {
  char *ori = dest;

  while ((*dest++ = *src++));

  return ori;
}

static inline void *memset(void *ptr, int val, size_t num) {
  unsigned char *p = ptr;

  while (num--) {
    *p++ = (unsigned char)val;
  }

  return ptr;
}

static inline void *memmove(void *dst, const void *src, size_t num) {
  unsigned char *d = dst;
  const unsigned char *s = src;

  if (d < s) {
    for (size_t i = 0; i < num; i++) {
      d[i] = s[i];
    }
  } else if (d > s) {
    for (size_t i = num; i > 0; i--) {
      d[i - 1] = s[i - 1];
    }
  }

  return dst;
}

#endif
