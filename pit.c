#include "pit.h"
#include "io.h"
#include "idt.h"

static volatile uint32_t ticks;
static void on_tick(registers_t* r){ (void)r; ticks++; }
uint32_t pit_ticks(void){ return ticks; }
void pit_init(uint32_t hz){
    ticks=0;
    uint32_t div = 1193180 / hz;
    outb(0x43, 0x36);
    outb(0x40, div & 0xFF);
    outb(0x40, (div>>8)&0xFF);
    irq_register(0, on_tick);
}
