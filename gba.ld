MEMORY {
 rom (rx) : ORIGIN = 0x08000000, LENGTH = 32M
 iw (rwx) : ORIGIN = 0x03000000, LENGTH = 32K
 ew (rw) : ORIGIN = 0x02000000, LENGTH = 256K
}
SECTIONS {
  .text : { *(.init) *(.text*) *(.rodata*) . = ALIGN(4); __data_load = .; } > rom
  .data : { __data_start = .; *(.iwram*) *(.data*) . = ALIGN(4); __data_end = .; } > iw AT> rom
  .bss (NOLOAD) : { __bss_start = .; *(.bss*) *(COMMON) . = ALIGN(4); __bss_end = .; } > iw
  .ewram (NOLOAD) : { *(.ewram*) } > ew
  .assets : { . = ALIGN(4); *(.assets*) } > rom
  /DISCARD/ : { *(.ARM*) *(.comment) *(.note*) }
}
