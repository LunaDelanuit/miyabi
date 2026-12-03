#ifndef FONT_H
#define FONT_H

#include <stdint.h>

#define FONT_WIDTH  8
#define FONT_HEIGHT 16
#define FONT_GLYPHS 256

extern const uint8_t font[FONT_GLYPHS][FONT_HEIGHT];

#endif
