#include "fb.h"
#include "miyabi.h"

/* Request the Limine framebuffer */
__attribute__((used, section(".limine_requests")))
volatile struct limine_framebuffer_request fbrq = {
  .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
  .revision = 0
};

/* Global definitions for foreground and background colours */
static uint32_t fg_colour = 0xFFFFFF;
static uint32_t bg_colour = 0xFFFFFF;

struct limine_framebuffer *fb;

/* Initialize the Limine framebuffer */
void fb_init(void) {
    if (!fbrq.response) {
        for (;;) __asm__ ("hlt");
    }

    fb = fbrq.response->framebuffers[0];

    if (!fb || !fb->address || fb->bpp != 32) {
        for (;;) __asm__ ("hlt");
    }

    /* Reset colours just in case colours are not what we want at boot */
    reset_colour();
}

/* Draw a pixel at a specific point */
void draw_pixel(uint32_t x, uint32_t y, uint32_t colour) {
    if (!fb) {
        for (;;) __asm__ ("hlt");
    }

    /* Check if the position doesn't exceed the framebuffer dimensions */
    if (x >= fb->width || y >= fb->height) {
        return;
    }

    /* Calculate the literal position of the pixel */
    uint32_t *pixel = (uint32_t *)(
        (uint8_t *)fb->address +
        y * fb->pitch +
        x * sizeof(uint32_t)
    );

    *pixel = colour;
}

/* Set terminal colours */
void set_colour(uint32_t fg, uint32_t bg) {
    fg_colour = fg;
    bg_colour = bg;
}

/*
    Reset terminal colours to standardized values  
    fg = 0xFFFFFF (pure white)  
    bg = 0x000000 (pure black)
*/
void reset_colour(void) {
    fg_colour = 0xFFFFFF;
    bg_colour = 0x000000;
}

/* Get foreground colour */
uint32_t get_fg_colour(void) {
    return fg_colour;
}

/* Get background colour */
uint32_t get_bg_colour(void) {
    return bg_colour;
}

/* Get framebuffer width */
uint32_t fb_get_width(void) {
    return fb ? fb->width : 0;
}

/* Get framebuffer height */
uint32_t fb_get_height(void) {
    return fb ? fb->height : 0;
}
