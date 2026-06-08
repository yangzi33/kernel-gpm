#ifndef GPM_VGA_H
#define GPM_VGA_H
#include <stdint.h>
void vga_init(void);
void vga_clear(void);
void vga_putc(char c);
void vga_puts(const char *s);
void vga_printf(const char *fmt, ...);
#endif
