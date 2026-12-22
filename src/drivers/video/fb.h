#ifndef FB_H
#define FB_H

#include <stdint.h>
#include "limine.h"

extern volatile struct limine_framebuffer_request fbrq;

void fb_init(void);

void fb_copy_pixel(uint32_t dst_x, uint32_t dst_y, uint32_t src_x, uint32_t src_y);

void draw_pixel(uint32_t x, uint32_t y, uint32_t colour);

void set_colour(uint32_t fg, uint32_t bg);
void reset_colour(void);
uint32_t get_fg_colour(void);
uint32_t get_bg_colour(void);

uint32_t fb_get_width(void);
uint32_t fb_get_height(void);

void scroll(void);

#endif
