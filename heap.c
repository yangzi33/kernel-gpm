#include "heap.h"
typedef struct block { uint32_t size; int free; struct block* next; } block_t;
#define HDR sizeof(block_t)

static block_t* head;
static uint32_t used;

void heap_init(void* start, uint32_t size){
    head=(block_t*)start;
    head->size=size-HDR; head->free=1; head->next=0;
    used=0;
}
static void split(block_t* b, uint32_t size){
    if(b->size >= size+HDR+8){
        block_t* n=(block_t*)((char*)b+HDR+size);
        n->size=b->size-size-HDR; n->free=1; n->next=b->next;
        b->size=size; b->next=n;
    }
}
void* kmalloc(uint32_t size){
    if(size==0) return 0;
    size=(size+7)&~7u;
    for(block_t* b=head;b;b=b->next){
        if(b->free && b->size>=size){
            split(b,size);
            b->free=0; used+=b->size;
            return (char*)b+HDR;
        }
    }
    return 0;
}
static void coalesce(void){
    for(block_t* b=head;b&&b->next;){
        if(b->free && b->next->free){ b->size+=HDR+b->next->size; b->next=b->next->next; }
        else b=b->next;
    }
}
void kfree(void* ptr){
    if(!ptr) return;
    block_t* b=(block_t*)((char*)ptr-HDR);
    if(b->free) return;
    b->free=1; used-=b->size; coalesce();
}
uint32_t heap_used(void){ return used; }
