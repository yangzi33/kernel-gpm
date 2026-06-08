#include "keyboard.h"
#include "io.h"
#include "idt.h"

static const char map[128] = {
0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b',
'\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
0,'a','s','d','f','g','h','j','k','l',';','\'','`',
0,'\\','z','x','c','v','b','n','m',',','.','/',0,
'*',0,' '
};
static const char shift_map[128] = {
0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b',
'\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',
0,'A','S','D','F','G','H','J','K','L',':','"','~',
0,'|','Z','X','C','V','B','N','M','<','>','?',0,
'*',0,' '
};

#define BUFSZ 128
static volatile char buf[BUFSZ];
static volatile int head, tail;
static int shift;

static void push(char c){ int n=(head+1)%BUFSZ; if(n!=tail){ buf[head]=c; head=n; } }

static void on_key(registers_t* r){
    (void)r;
    uint8_t sc = inb(0x60);
    if(sc==0x2A||sc==0x36){ shift=1; return; }
    if(sc==0xAA||sc==0xB6){ shift=0; return; }
    if(sc & 0x80) return;
    char c = shift ? shift_map[sc] : map[sc];
    if(c) push(c);
}
void kb_init(void){ head=tail=0; shift=0; irq_register(1, on_key); }
char kb_getchar(void){
    while(head==tail) __asm__ volatile("hlt");
    char c = buf[tail]; tail=(tail+1)%BUFSZ; return c;
}
