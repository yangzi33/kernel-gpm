#ifndef GPM_PIT_H
#define GPM_PIT_H
#include <stdint.h>
void pit_init(uint32_t hz);
uint32_t pit_ticks(void);
#endif
