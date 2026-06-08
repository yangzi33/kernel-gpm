#include <stdint.h>
#include "vga.h"
#include "gdt.h"
#include "idt.h"
#include "pit.h"
#include "keyboard.h"
#include "pmm.h"
#include "paging.h"
#include "heap.h"
#include "shell.h"
#include "multiboot.h"

extern char kernel_end;

void kmain(uint32_t magic, uint32_t mbinfo) {
    vga_init();
    vga_printf("gpm kernel booted.\n");
    gdt_init();
    idt_init();
    pit_init(100);
    kb_init();

    uint32_t total_kib = 1024;
    if(magic==MULTIBOOT_BOOTLOADER_MAGIC){
        multiboot_info_t* mb=(multiboot_info_t*)mbinfo;
        if(mb->flags & 1) total_kib = mb->mem_lower + mb->mem_upper;
    }
    uint32_t total_frames=(uint32_t)(((uint64_t)total_kib*1024)/4096);
    pmm_init(total_frames);
    uint32_t kend_frame=((uint32_t)&kernel_end+0xFFF)/0x1000;
    for(uint32_t f=0; f<=kend_frame && f<total_frames; f++) pmm_reserve(f);

    paging_init(64*1024*1024);
    heap_init((void*)0x01000000, 8*1024*1024);

    __asm__ volatile("sti");
    shell_run();
    for(;;) __asm__ volatile("hlt");
}
