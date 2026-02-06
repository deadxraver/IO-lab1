.PHONY: all clean

PREFIX=riscv64-linux-gnu
#CC=$(PREFIX)-gcc
#CFLAGS=-std=c11 -O2 -g3 -Wall -Wextra -march=rv32im -mabi=ilp32 -ffreestanding -nostdlib
CC=clang
CFLAGS=-std=c11 -O2 -g3 -Wall -Wextra --target=riscv32 -ffreestanding -nostdlib
QEMU=qemu-system-riscv32

BUILD=target

all: build
	# TODO:

build: src/*
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -Wl,-Tkernel.ld -Wl,-Map=kernel.map -o $(BUILD)/kernel.elf src/kernel.c

qemu: build
	$(QEMU) -smp 2 -machine virt -bios default -nographic -serial mon:stdio --no-reboot -kernel $(BUILD)/kernel.elf

clean:
	rm -rf build target *.map
