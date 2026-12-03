#include "miyabi.h"
#include "logger.h"
#include "drivers/video/fb.h"
#include "drivers/video/console.h"

const char *MIYABI_VERSION = "0.1";

/* Main kernel entry point */
void kmain(void) {
  const char *LOG_ID = "miya | main";
  
  fb_init();

  if (!logger_init(TRACE)) {
    set_colour(0xFF0000, get_bg_colour());
    kprintf("Unable to setup logger; halting...\n");
    reset_colour();
    for (;;) __asm__ ("hlt");
  }
    
  clear();

  struct limine_framebuffer *fb = fbrq.response->framebuffers[0];

  kprintf("Welcome to Miyabi %s!\n\n", MIYABI_VERSION);

  klogf(LOG_ID, TRACE, "This is a trace message...");
  klogf(LOG_ID, DEBUG, "This is a debug message...");
  klogf(LOG_ID, INFO,  "This is an info message...");
  klogf(LOG_ID, WARN,  "This is a warning message...");
  klogf(LOG_ID, ERROR, "This is an error message...");
  klogf(LOG_ID, FATAL, "This is a fatal error message...");
  klogf(LOG_ID, PANIC, "This is a very bad message...");
    
  for (;;) __asm__ ("hlt");
}
