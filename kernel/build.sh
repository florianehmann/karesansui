#!/bin/sh

CFLAGS_COMMON="--target=riscv32-unknown-elf -march=rv32im -mabi=ilp32 -nostdlib -g"
CFLAGS="$CFLAGS_COMMON -Wmissing-prototypes -Wall -Wextra -ffreestanding -O0"
clang $CFLAGS_COMMON -c start.S -o start.o
clang $CFLAGS -c main.c -o main.o
clang $CFLAGS -c uart.c -o uart.o
clang $CFLAGS -c trap.c -o trap.o
ld.lld -T link.ld -o app.elf start.o main.o uart.o trap.o

#llvm-objdump -d -M no-aliases,numeric app.elf
