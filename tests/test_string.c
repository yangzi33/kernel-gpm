#include <assert.h>
#include "../string.h"
#include <stdio.h>

int main(void) {
    char buf[8];
    kmemset(buf, 'A', 4); buf[4] = 0;
    assert(kstrlen(buf) == 4);
    char dst[8];
    kmemcpy(dst, "hi", 3);
    assert(kstrcmp(dst, "hi") == 0);
    assert(kstrcmp("a", "b") < 0);
    assert(kstrncmp("abc", "abd", 2) == 0);
    assert(kstrncmp("abc", "abd", 3) != 0);
    printf("test_string OK\n");
    return 0;
}
