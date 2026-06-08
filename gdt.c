#include "gdt.h"
#include <stdint.h>

struct gdt_entry { uint16_t lim0; uint16_t base0; uint8_t base1; uint8_t access; uint8_t gran; uint8_t base2; } __attribute__((packed));
struct gdt_ptr { uint16_t limit; uint32_t base; } __attribute__((packed));

static struct gdt_entry gdt[3];
static struct gdt_ptr gp;
extern void gdt_flush(uint32_t);

static void set(int i, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran){
    gdt[i].base0=base&0xFFFF; gdt[i].base1=(base>>16)&0xFF; gdt[i].base2=(base>>24)&0xFF;
    gdt[i].lim0=limit&0xFFFF; gdt[i].gran=((limit>>16)&0x0F)|(gran&0xF0); gdt[i].access=access;
}
void gdt_init(void){
    gp.limit=sizeof(gdt)-1; gp.base=(uint32_t)&gdt;
    set(0,0,0,0,0);
    set(1,0,0xFFFFF,0x9A,0xC0);
    set(2,0,0xFFFFF,0x92,0xC0);
    gdt_flush((uint32_t)&gp);
}
