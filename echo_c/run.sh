#!/bin/sh

qemu-system-riscv32 -machine virt -nographic -bios none -kernel app.elf
