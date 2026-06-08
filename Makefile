CC      := gcc
AS      := gcc
CFLAGS  := -m32 -std=gnu11 -ffreestanding -fno-stack-protector -fno-pic -fno-pie -nostdlib -Wall -Wextra
ASFLAGS := -m32
LDFLAGS := -m32 -ffreestanding -nostdlib -no-pie -Wl,--build-id=none -T linker.ld

C_SRC := $(wildcard *.c)
S_SRC := $(wildcard *.s)
OBJ   := $(C_SRC:.c=.o) $(S_SRC:.s=.o)

all: gpm.elf

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
%.o: %.s
	$(AS) $(ASFLAGS) -c $< -o $@

gpm.elf: $(OBJ) linker.ld
	$(CC) $(LDFLAGS) $(OBJ) -o $@

run: gpm.elf
	qemu-system-i386 -kernel gpm.elf

test:
	gcc -I. tests/test_string.c string.c -o /tmp/t_string && /tmp/t_string
	gcc -I. tests/test_pmm.c pmm.c -o /tmp/t_pmm && /tmp/t_pmm
	gcc -I. tests/test_heap.c heap.c -o /tmp/t_heap && /tmp/t_heap

clean:
	rm -f *.o gpm.elf
