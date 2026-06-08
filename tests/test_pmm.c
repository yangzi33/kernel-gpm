#include <assert.h>
#include <stdio.h>
#include "../pmm.h"

int main(void){
    pmm_init(1024);
    assert(pmm_free_count()==1024);
    assert(pmm_used_count()==0);
    pmm_reserve(0); pmm_reserve(1);
    assert(pmm_used_count()==2);
    int a=pmm_alloc(), b=pmm_alloc();
    assert(a>=0 && b>=0 && a!=b);
    assert(pmm_used_count()==4);
    pmm_free(a);
    assert(pmm_used_count()==3);
    int c=pmm_alloc();
    assert(c==a);
    printf("test_pmm OK\n");
    return 0;
}
