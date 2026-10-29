#!/bin/sh

qemu-system-riscv32 -d int -machine virt -nographic -bios none -kernel app.elf
