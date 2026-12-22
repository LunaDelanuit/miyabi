CC = gcc
AS = nasm

LIMINE = limine
LIMINE_DIR = $(shell $(LIMINE) --print-datadir)
OVMF = /usr/share/edk2/x64/OVMF.4m.fd

CFLAGS = -std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-stack-protector \
         -fno-pic -fno-pie -mno-red-zone -mgeneral-regs-only  \
	 -mcmodel=kernel -Isrc
LDFLAGS = -nostdlib -static -no-pie -Wl,-T,linker.ld \
          -Wl,-z,max-page-size=0x1000 -Wl,--build-id=none

SOURCES := $(shell find src -type f -name '*.c')
ASM_SOURCES := $(shell find src -type f -name '*.asm')
ASM_OBJECTS := $(patsubst src/%.asm,build/%_asm.o,$(ASM_SOURCES))
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES)) $(ASM_OBJECTS)
DEPS := $(OBJECTS:.o=.d)

LIMINE_FILES := $(addprefix $(LIMINE_DIR)/,limine-bios.sys limine-bios-cd.bin \
                limine-uefi-cd.bin BOOTX64.EFI)

MEMORY := 256M

.PHONY: all run clean

all: build/miyabi.iso

build/miyabi.elf: $(OBJECTS) linker.ld
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS)

build/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

build/%_asm.o: src/%.asm
	@mkdir -p $(@D)
	$(AS) -f elf64 $< -o $@

build/miyabi.iso: build/miyabi.elf limine.conf $(LIMINE_FILES)
	mkdir -p build/iso/boot/limine build/iso/EFI/BOOT
	cp build/miyabi.elf build/iso/boot/miyabi
	cp limine.conf $(LIMINE_FILES) build/iso/boot/limine/
	cp $(LIMINE_DIR)/BOOTX64.EFI build/iso/EFI/BOOT/
	xorriso -as mkisofs -R -r -J \
		-b boot/limine/limine-bios-cd.bin -no-emul-boot \
		-boot-load-size 4 -boot-info-table \
		--efi-boot boot/limine/limine-uefi-cd.bin \
		-efi-boot-part --efi-boot-image --protective-msdos-label \
		build/iso -o $@
	$(LIMINE) bios-install $@

run: build/miyabi.iso
	qemu-system-x86_64 -machine q35 -cpu qemu64 -m $(MEMORY) \
	-bios $(OVMF) -cdrom build/miyabi.iso -boot d \
	-no-reboot -no-shutdown \
	-d int,cpu_reset,guest_errors \
	-D qemu.log

clean:
	rm -rf build

-include $(DEPS)
