#include "string.h"
void *kmemset(void *d, int c, size_t n){unsigned char*p=d;while(n--)*p++=(unsigned char)c;return d;}
void *kmemcpy(void *d, const void *s, size_t n){unsigned char*a=d;const unsigned char*b=s;while(n--)*a++=*b++;return d;}
size_t kstrlen(const char*s){size_t n=0;while(s[n])n++;return n;}
int kstrcmp(const char*a,const char*b){while(*a&&*a==*b){a++;b++;}return (int)(unsigned char)*a-(int)(unsigned char)*b;}
int kstrncmp(const char*a,const char*b,size_t n){while(n&&*a&&*a==*b){a++;b++;n--;}return n?(int)(unsigned char)*a-(int)(unsigned char)*b:0;}
