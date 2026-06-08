#include "paging.h"
#define ENTRIES 1024
static uint32_t page_dir[ENTRIES] __attribute__((aligned(4096)));
void paging_init(uint32_t map_bytes){
    uint32_t pages4m = (map_bytes + 0x3FFFFF) / 0x400000;
    if(pages4m>ENTRIES) pages4m=ENTRIES;
    for(uint32_t i=0;i<ENTRIES;i++) page_dir[i]=0;
    for(uint32_t i=0;i<pages4m;i++) page_dir[i] = (i*0x400000) | 0x83;
    __asm__ volatile(
        "mov %0, %%cr3\n"
        "mov %%cr4, %%eax\n"
        "or $0x10, %%eax\n"
        "mov %%eax, %%cr4\n"
        "mov %%cr0, %%eax\n"
        "or $0x80000000, %%eax\n"
        "mov %%eax, %%cr0\n"
        :: "r"(page_dir) : "eax", "cc", "memory");
}
