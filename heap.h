#ifndef GPM_HEAP_H
#define GPM_HEAP_H
#include <stdint.h>
void   heap_init(void *start, uint32_t size);
void  *kmalloc(uint32_t size);
void   kfree(void *ptr);
uint32_t heap_used(void);
#endif
