SRCS := $(wildcard kernel/*.c kernel/*.S)
OBJS := $(patsubst kernel/%,build/%.o,$(SRCS))

QEMU = qemu-system-riscv32
CC = clang
LD = ld.lld

CFLAGS = --target=riscv32-unknown-elf -march=rv32im -mabi=ilp32
CFLAGS += -nostdlib
CFLAGS += -g
CFLAGS += -O0
CFLAGS += -ffreestanding
CFLAGS += -Wall -Wextra -Wmissing-prototypes

build/kare.elf: $(OBJS) kernel/link.ld
	$(LD) -T kernel/link.ld -o $@ $(OBJS)

build/%.c.o: kernel/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

build/%.S.o: kernel/%.S
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJS:.o=.d)

clean:
	rm -rf build

QEMUOPTS = -machine virt -bios none -kernel build/kare.elf
QEMUOPTS += -m 128M -smp 1 -nographic
# QEMUOPTS += -d int

qemu: build/kare.elf
	$(QEMU) $(QEMUOPTS)

qemu-gdb: build/kare.elf
	$(QEMU) $(QEMUOPTS) -S -s

gdb: build/kare.elf
	riscv64-elf-gdb -x gdbinit $<
