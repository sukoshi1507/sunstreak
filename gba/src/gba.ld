OUTPUT_ARCH(arm)
ENTRY(_start)
MEMORY { rom : ORIGIN = 0x08000000, LENGTH = 32M  iwram : ORIGIN = 0x03000000, LENGTH = 0x7A00  ewram : ORIGIN = 0x02000000, LENGTH = 256K }
SECTIONS {
  .text : { KEEP(*(.crt0)) *(.text .text.*) *(.rodata .rodata.*) KEEP(*(.rodata)) . = ALIGN(4); } > rom
  __iwram_lma = LOADADDR(.iwram);
  .iwram : ALIGN(4) { __iwram_start = .; *(.iwram.text .iwram.text.*) . = ALIGN(4); *(.data .data.*) . = ALIGN(4); __iwram_end = .; } > iwram AT > rom
  .bss (NOLOAD) : ALIGN(4) { __bss_start = .; *(.bss .bss.*) *(COMMON) . = ALIGN(4); __bss_end = .; } > iwram
  .ewram (NOLOAD) : ALIGN(4) { __ewram_start = .; *(.ewram) . = ALIGN(4); __ewram_end = .; } > ewram
  /DISCARD/ : { *(.comment) *(.ARM.*) *(.note*) }
}
