ENTRY(_start)
SECTIONS {
  . = 1M;
  .text BLOCK(4K) : ALIGN(4K) { *(.multiboot) *(.text) }
  .rodata BLOCK(4K) : ALIGN(4K) { *(.rodata*) }
  .data BLOCK(4K) : ALIGN(4K) { *(.data) }
  .bss BLOCK(4K) : ALIGN(4K) { *(COMMON) *(.bss) }
  kernel_end = .;
  /DISCARD/ : { *(.eh_frame) *(.eh_frame_hdr) *(.note.gnu.build-id) *(.comment) }
}
