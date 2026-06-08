#!/bin/sh
exec qemu-system-i386 -kernel gpm.elf "$@"
