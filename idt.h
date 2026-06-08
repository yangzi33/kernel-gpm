#ifndef GPM_IDT_H
#define GPM_IDT_H
#include <stdint.h>
typedef struct {
    uint32_t ds;
    uint32_t edi, esi, ebp, esp_dummy, ebx, edx, ecx, eax;
    uint32_t int_no, err_code;
    uint32_t eip, cs, eflags, useresp, ss;
} registers_t;

typedef void (*irq_handler_t)(registers_t*);
void idt_init(void);
void irq_register(int irq, irq_handler_t h);
#endif
