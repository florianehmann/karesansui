#!/bin/sh

CFLAGS_COMMON="--target=riscv32-unknown-elf -march=rv32i -mabi=ilp32 -nostdlib -g"
clang $CFLAGS_COMMON -c start.s -o start.o
ld.lld -T link.ld -o app.elf start.o 

#llvm-objdump -d -M no-aliases,numeric app.elf
