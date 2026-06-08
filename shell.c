#include "shell.h"
#include "vga.h"
#include "keyboard.h"
#include "string.h"
#include "pit.h"
#include "pmm.h"
#include "heap.h"

#define LINESZ 128
static char line[LINESZ];

static void readline(void){
    int n=0;
    for(;;){
        char c=kb_getchar();
        if(c=='\n'){ vga_putc('\n'); line[n]=0; return; }
        if(c=='\b'){ if(n){ n--; vga_putc('\b'); } continue; }
        if(n<LINESZ-1){ line[n++]=c; vga_putc(c); }
    }
}
static void run(const char* cmd){
    if(kstrcmp(cmd,"help")==0)
        vga_printf("commands: help clear echo <t> ticks mem\n");
    else if(kstrcmp(cmd,"clear")==0) vga_clear();
    else if(kstrncmp(cmd,"echo ",5)==0) vga_printf("%s\n", cmd+5);
    else if(kstrcmp(cmd,"echo")==0) vga_putc('\n');
    else if(kstrcmp(cmd,"ticks")==0) vga_printf("ticks=%u\n", pit_ticks());
    else if(kstrcmp(cmd,"mem")==0)
        vga_printf("frames: %u used / %u free; heap used=%u bytes\n",
            pmm_used_count(), pmm_free_count(), heap_used());
    else if(cmd[0]==0) ;
    else vga_printf("unknown: %s\n", cmd);
}
void shell_run(void){
    vga_printf("gpm shell. type 'help'.\n");
    for(;;){ vga_printf("gpm> "); readline(); run(line); }
}
