#include "miyabi.h"
#include "logger.h"
#include "drivers/video/fb.h"
#include "drivers/video/console.h"
#include "lib/string.h"
#include "arch/gdt.h"
#include "arch/idt.h"

const char *MIYABI_VERSION = "0.1";

/* Main kernel entry point */
void kmain(void) {
  const char *LOG_ID = "miya | main";

  __asm__ ("cli");

  gdt_init();

  fb_init();
  
  idt_init();

  if (!logger_init(TRACE)) {
    set_colour(0xFF0000, get_bg_colour());
    kprintf("Unable to setup logger; halting...\n");
    reset_colour();
    for (;;) __asm__ ("hlt");
  }
    
  clear();

  struct limine_framebuffer *fb = fbrq.response->framebuffers[0];

  /* Very obstructive banner cuz i said so */
  set_colour(0x663399, get_bg_colour());
  kprintf("                   ############                    \n");
  kprintf("              #############                        \n");
  kprintf("           ############                            \n");
  kprintf("         ############                              \n");
  kprintf("       ############                                \n");
  kprintf("     #############                ###  ###         \n");
  kprintf("    ##########################    ##    ##         \n");
  kprintf("   ############         ###      ###    ###        \n");
  kprintf("  #############  ##     ###     ################   \n");
  kprintf(" #############  ###     ###    #################   \n");
  kprintf(" ############   ###     ###   #####     ###        \n");
  kprintf("#############   ##      ###  ######     ###        \n");
  kprintf("#############  ###      ###  ## ###     ###        \n");
  kprintf("#############  ###############  ###############    \n");
  kprintf("#############         #####     ###     ###        \n");
  kprintf("#############        ######     ###     ###        \n");
  kprintf("#############       ### ###     ###     ###        \n");
  kprintf(" ############     ####  ###     ###############    \n");
  kprintf(" #############   ####   ###     ###     ###        \n");
  kprintf("  ############# ###     ###     ###     ###        \n");
  kprintf("   ###############      ###     ###     ###        \n");
  kprintf("    ############        ###     ################   \n");
  kprintf("     ############# ########     ###                \n");
  kprintf("       ############             ###                \n");
  kprintf("         ############                              \n");
  kprintf("           ############                            \n");
  kprintf("              #############                        \n");
  kprintf("                   ############                    \n\n");
  reset_colour();

  kprintf("Miyabi %s | Copyright (c) 2026 Luna Delanuit & contributors.\n", MIYABI_VERSION);
  kprintf("Licensed under the GNU General Public License v3.0 or later.\n");

  for (int i = 0;; i++) {
    kprintf("%i\n", i);
  }
  
  klogf(LOG_ID, WARN, "Reached end of kernel; halting..."); 
  for (;;) __asm__ ("hlt");
}
