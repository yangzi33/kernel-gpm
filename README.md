# gpmkernel

A from-scratch 32-bit x86 toy kernel. Boots in QEMU, sets up interrupts, reads the
keyboard, enables paging with a heap allocator, and drops you into a tiny in-kernel
shell. Not the real Linux kernel — a minimal OS you can read end to end. Built in milestones: boot → interrupts → drivers → memory → shell.

## What it does

- Multiboot v1 kernel, loaded directly by QEMU's `-kernel`.
- VGA text console (printf-lite, scrolling).
- Flat GDT, IDT with PIC remap, CPU exception panic screen.
- PIT timer (~100 Hz) and PS/2 keyboard driver.
- Bitmap physical frame allocator, 2-level paging, `kmalloc`/`kfree` heap.
- Interactive shell: `help`, `clear`, `echo`, `ticks`, `mem`.

## Requirements

```sh
sudo apt install qemu-system-x86 gcc-multilib make
```

(Host `gcc` is used in freestanding mode — no cross-compiler, NASM, or GRUB needed.)

## Build & run

```sh
make        # produces gpm.elf
./run.sh    # boots it in QEMU
```

## Layout

```
boot.s        Multiboot header, entry, stack
kmain.c       init sequence -> shell
vga.*         text console
gdt.* idt.*   descriptor tables, interrupts
pit.* keyboard.*  timer + keyboard drivers
paging.* heap.*   memory management
shell.*       command loop
string.*      freestanding libc bits
linker.ld     link at 1 MiB
```
