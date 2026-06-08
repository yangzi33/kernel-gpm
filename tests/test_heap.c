#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../heap.h"

int main(void){
    void* region = malloc(1<<20);
    heap_init(region, 1<<20);
    assert(heap_used()==0);
    char* a = kmalloc(100);
    char* b = kmalloc(200);
    assert(a && b && a!=b);
    a[0]=1; b[199]=2;
    assert(heap_used() >= 300);
    uint32_t before = heap_used();
    kfree(a);
    assert(heap_used() < before);
    char* c = kmalloc(50);
    assert(c==a);

    /* coalesce: two adjacent frees must merge so a larger alloc reuses them */
    void* region2 = malloc(1<<20);
    heap_init(region2, 1<<20);
    char* p1 = kmalloc(100);
    char* p2 = kmalloc(100);
    char* p3 = kmalloc(100); (void)p3;
    kfree(p1); kfree(p2);
    char* big = kmalloc(180);   /* > one 104B block; only fits if p1+p2 merged */
    assert(big==p1);

    /* double-free must be a safe no-op (not corrupt used) */
    uint32_t u = heap_used();
    kfree(p3); kfree(p3);
    assert(heap_used() <= u);

    printf("test_heap OK\n");
    return 0;
}
