#ifndef GPM_PMM_H
#define GPM_PMM_H
#include <stdint.h>
void     pmm_init(uint32_t total_frames);
void     pmm_reserve(uint32_t frame);
int32_t  pmm_alloc(void);
void     pmm_free(uint32_t frame);
uint32_t pmm_used_count(void);
uint32_t pmm_free_count(void);
#endif
