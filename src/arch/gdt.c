#include "gdt.h"

#define GDT_ENTRIES 3

struct gdt_entry {
  uint16_t limit_low;
  uint16_t base_low;
  uint8_t  base_middle;
  uint8_t  access;
  uint8_t  granularity;
  uint8_t  base_high;
}__attribute__((packed));

struct gdt_ptr {
  uint16_t limit;
  uint64_t base;
}__attribute__((packed));

static struct gdt_entry gdt[GDT_ENTRIES];
static struct gdt_ptr gdtr;

extern void gdt_load(struct gdt_ptr *ptr);

static void gdt_set_entry(uint8_t index, uint8_t access, uint8_t granularity) {
  gdt[index].limit_low = 0;
  gdt[index].base_low = 0;
  gdt[index].base_middle = 0;
  gdt[index].access = access;
  gdt[index].granularity = granularity;
  gdt[index].base_high = 0;
}

void gdt_init(void) {
  gdt_set_entry(0, 0x00, 0x00); /* Null Segment */
  gdt_set_entry(1, 0x9A, 0x20); /* Kernel Code */
  gdt_set_entry(2, 0x92, 0x00); /* Kernel Data */

  gdtr.limit = sizeof(gdt) - 1;
  gdtr.base = (uint64_t)gdt;

  gdt_load(&gdtr);
}
