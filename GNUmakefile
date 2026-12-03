CC = gcc
LIMINE = limine
LIMINE_DIR = $(shell $(LIMINE) --print-datadir)
OVMF = /usr/share/edk2/x64/OVMF.4m.fd

CFLAGS = -std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-stack-protector \
         -fno-pic -fno-pie -mno-red-zone -mcmodel=kernel -Isrc
LDFLAGS = -nostdlib -static -no-pie -Wl,-T,linker.ld \
          -Wl,-z,max-page-size=0x1000 -Wl,--build-id=none

SOURCES := $(shell find src -type f -name '*.c')
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES))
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

# If you want to alternatively emulate using QEMU
# I don't use QEMU and use real hardware
run: build/miyabi.iso
	qemu-system-x86_64 -machine q35 -cpu qemu64 -m $(MEMORY) \
		-bios $(OVMF) -cdrom build/miyabi.iso -boot d

clean:
	rm -rf build

-include $(DEPS)
