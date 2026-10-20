#!/bin/sh

clang --target=riscv32 -march=rv32i -mabi=ilp32 -nostdlib -fuse-ld=lld -T link.ld -o echo.elf echo.s

llvm-objdump -d -M no-aliases,numeric echo.elf
