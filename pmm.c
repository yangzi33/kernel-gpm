#include "pmm.h"
#define MAXF 32768
static uint32_t bitmap[MAXF/32];
static uint32_t nframes, used;
static void set(uint32_t f){ bitmap[f/32]|=(1u<<(f%32)); }
static void clr(uint32_t f){ bitmap[f/32]&=~(1u<<(f%32)); }
static int test(uint32_t f){ return bitmap[f/32]&(1u<<(f%32)); }
void pmm_init(uint32_t total_frames){
    nframes = total_frames>MAXF?MAXF:total_frames;
    used=0;
    for(uint32_t i=0;i<MAXF/32;i++) bitmap[i]=0;
}
void pmm_reserve(uint32_t f){ if(f<nframes && !test(f)){ set(f); used++; } }
int32_t pmm_alloc(void){
    for(uint32_t i=0;i<nframes;i++) if(!test(i)){ set(i); used++; return (int32_t)i; }
    return -1;
}
void pmm_free(uint32_t f){ if(f<nframes && test(f)){ clr(f); used--; } }
uint32_t pmm_used_count(void){ return used; }
uint32_t pmm_free_count(void){ return nframes-used; }
