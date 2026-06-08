#include "vga.h"
#include "io.h"
#include <stdarg.h>

#define VGA ((volatile uint16_t*)0xB8000)
#define COLS 80
#define ROWS 25
static int row, col;
static uint8_t color = 0x0F;

static void move_cursor(void){
    uint16_t pos = row*COLS+col;
    outb(0x3D4,14); outb(0x3D5,pos>>8);
    outb(0x3D4,15); outb(0x3D5,pos&0xFF);
}
void vga_clear(void){
    for(int i=0;i<COLS*ROWS;i++) VGA[i]=((uint16_t)color<<8)|' ';
    row=col=0; move_cursor();
}
void vga_init(void){ color=0x0F; vga_clear(); }
static void scroll(void){
    if(row<ROWS) return;
    for(int i=0;i<COLS*(ROWS-1);i++) VGA[i]=VGA[i+COLS];
    for(int i=COLS*(ROWS-1);i<COLS*ROWS;i++) VGA[i]=((uint16_t)color<<8)|' ';
    row=ROWS-1;
}
void vga_putc(char c){
    if(c=='\n'){ col=0; row++; }
    else if(c=='\b'){ if(col){col--; VGA[row*COLS+col]=((uint16_t)color<<8)|' ';} }
    else if(c=='\r'){ col=0; }
    else { VGA[row*COLS+col]=((uint16_t)color<<8)|(uint8_t)c; col++; }
    if(col>=COLS){ col=0; row++; }
    scroll(); move_cursor();
}
void vga_puts(const char*s){ while(*s) vga_putc(*s++); }

static void putint(unsigned v, int base, int sign){
    char tmp[16]; int i=0;
    if(sign && (int)v<0){ vga_putc('-'); v=0u-v; }
    if(v==0){ vga_putc('0'); return; }
    const char*d="0123456789abcdef";
    while(v){ tmp[i++]=d[v%base]; v/=base; }
    while(i) vga_putc(tmp[--i]);
}
void vga_printf(const char*fmt,...){
    va_list ap; va_start(ap,fmt);
    for(; *fmt; fmt++){
        if(*fmt!='%'){ vga_putc(*fmt); continue; }
        fmt++;
        switch(*fmt){
            case 's': vga_puts(va_arg(ap,const char*)); break;
            case 'c': vga_putc((char)va_arg(ap,int)); break;
            case 'd': putint(va_arg(ap,unsigned),10,1); break;
            case 'u': putint(va_arg(ap,unsigned),10,0); break;
            case 'x': putint(va_arg(ap,unsigned),16,0); break;
            case '%': vga_putc('%'); break;
            default: vga_putc('%'); vga_putc(*fmt); break;
        }
    }
    va_end(ap);
}
