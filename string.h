#ifndef GPM_STRING_H
#define GPM_STRING_H
#include <stddef.h>
void  *kmemset(void *d, int c, size_t n);
void  *kmemcpy(void *d, const void *s, size_t n);
size_t kstrlen(const char *s);
int    kstrcmp(const char *a, const char *b);
int    kstrncmp(const char *a, const char *b, size_t n);
#endif
