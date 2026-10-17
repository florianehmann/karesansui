#!/bin/sh

clang --target=riscv32 -march=rv32i -mabi=ilp32 -nostdlib -fuse-ld=lld -T link.ld -o hello.elf hello.s

# Creates a raw binary file of what needs to be loaded into RAM (0x80000000) on the machine
# llvm-objcopy -O binary hello.elf hello.bin

llvm-objdump -d -M no-aliases,numeric hello.elf
