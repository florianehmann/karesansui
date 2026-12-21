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

QEMUOPTS = -machine virt -bios default -kernel build/kare.elf
QEMUOPTS += -m 128M -smp 1 -nographic
# QEMUOPTS += -d int

qemu: build/kare.elf
	@$(QEMU) $(QEMUOPTS)

qemu-gdb: build/kare.elf
	$(QEMU) $(QEMUOPTS) -S -s

gdb: build/kare.elf
	riscv64-elf-gdb -x gdbinit $<

test: LOG = build/smoke_test.log
test: TIMEOUT = 1
test: build/kare.elf
	@timeout --foreground $(TIMEOUT) $(QEMU) $(QEMUOPTS) > $(LOG) 2>$(LOG).err ; \
	status=$$?; \
	if [ "$$status" -ne 124 ]; then \
		echo "Emulator didn't run until timeout:"; \
		cat $(LOG); echo; cat $(LOG).err; echo; \
		exit 1; \
	fi; \
	a=$$(grep -o A $(LOG) | wc -l); \
	b=$$(grep -o B $(LOG) | wc -l); \
	tick=$$(grep -o '\.' $(LOG) | wc -l); \
	: "each process runs at least twice"; \
	if [ "$$a" -le 2 ] || [ "$$b" -le 2 ]; then \
		echo "Processes didn't run right"; \
		cat $(LOG); echo; cat $(LOG).err; echo; \
		exit 1; \
	fi; \
	if [ "$$tick" -eq 0 ]; then \
		echo "Captured no timer ticks"; \
		cat $(LOG); echo; cat $(LOG).err; echo; \
		exit 1; \
	fi; \
	echo "Success: Doesn't immediately catch fire."
.PHONY: test
