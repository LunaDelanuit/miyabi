#include "idt.h"
#include "drivers/video/console.h"
#include "drivers/video/fb.h"

#define IDT_ENTRIES 256

#define ISR_LIST \
  X(0) X(1) X(2) X(3) X(4) X(5) X(6) X(7) \
  X(8) X(9) X(10) X(11) X(12) X(13) X(14) X(15) \
  X(16) X(17) X(18) X(19) X(20) X(21) X(22) X(23) \
  X(24) X(25) X(26) X(27) X(28) X(29) X(30) X(31)

#define X(n) extern void isr##n(void);
ISR_LIST
#undef X

#define X(n) (uint64_t)isr##n,

static const uint64_t isr_handlers[32] = {
  ISR_LIST
};

#undef X

struct idt_entry {
  uint16_t offset_low;
  uint16_t selector;
  uint8_t  ist;
  uint8_t  attributes;
  uint16_t offset_middle;
  uint32_t offset_high;
  uint32_t reserved;
}__attribute__((packed));

struct idt_ptr {
  uint16_t limit;
  uint64_t base;
}__attribute__((packed));

struct interrupt_frame {
  uint64_t r15;
  uint64_t r14;
  uint64_t r13;
  uint64_t r12;
  uint64_t r11;
  uint64_t r10;
  uint64_t r9;
  uint64_t r8;
  uint64_t rsi;
  uint64_t rdi;
  uint64_t rbp;
  uint64_t rdx;
  uint64_t rcx;
  uint64_t rbx;
  uint64_t rax;

  uint64_t vector;
  uint64_t error_code;

  uint64_t rip;
  uint64_t cs;
  uint64_t rflags;
}__attribute__((packed));

static struct idt_entry idt[IDT_ENTRIES];
static struct idt_ptr idtr;

extern void idt_load(struct idt_ptr *ptr);

static void idt_set_gate(uint8_t vector, uint64_t handler, uint8_t attributes, uint8_t ist) {
  idt[vector].offset_low = handler & 0xFFFF;
  idt[vector].selector = 0x08;
  idt[vector].ist = ist & 0x07;
  idt[vector].attributes = attributes;
  idt[vector].offset_middle = (handler >> 16) & 0xFFFF;
  idt[vector].offset_high = (handler >> 32) & 0xFFFFFFFF;
  idt[vector].reserved = 0;
}

void idt_init(void) {
  for (uint8_t i = 0; i < 32; i++) {
    idt_set_gate(i, isr_handlers[i], 0x8E, 0);
  }
  
  idtr.limit = sizeof(idt) - 1;
  idtr.base = (uint64_t)idt;

  idt_load(&idtr);
}

/* These functions must ONLY be used after the framebuffer is initalized */

static const char *exception_names[32] = {
  "Divide Error",
  "Debug",
  "NMI",
  "Breakpoint",
  "Overflow",
  "BOUND Range Exceeded",
  "Invalid Opcode",
  "Device Not Available",
  "Double Fault",
  "Reserved", /* CSO is legacy and should not be supported */
  "Invalid TSS",
  "Segment Not Present",
  "Stack-Segment Fault",
  "General Protection",
  "Page Fault",
  "Reserved",
  "x87 Floating-Point Exception",
  "Alignment Check",
  "Machine Check",
  "SIMD Floating-Point Exception",
  "Virtualization Exception (Intel)", /* Intel specific */
  "Control Protection Exception",
  "Reserved",
  "Reserved",
  "Reserved",
  "Reserved",
  "Reserved",
  "Reserved",
  "Hypervisor Injection Exception (AMD)", /* AMD specific */
  "VMM Communication Exception (AMD)", /* AMD specific */
  "Security Exception (AMD)", /* AMD specific */
  "Reserved"
};

void exception_handler(struct interrupt_frame *frame) {
  set_colour(0xFF0000, get_bg_colour());
  kprintf("CPU Exception!\n");
  kprintf("Exception: %s\n", exception_names[frame->vector]);
  kprintf("Vector: %u\n", (unsigned int)frame->vector);
  kprintf("Error code: %u\n", (unsigned int)frame->error_code);

  for (;;) __asm__ volatile ("cli; hlt");
}
