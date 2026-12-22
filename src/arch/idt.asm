bits 64
default rel

section .text

global idt_load

idt_load:
  lidt [rdi]
  ret
