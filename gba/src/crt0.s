    .section .crt0,"ax"
    .global _start
    .cpu arm7tdmi
    .arm
_start: b reset
    .incbin "src/logo.bin"
    .ascii "SUNSTREAK\0\0\0"
    .ascii "BSNE"
    .ascii "00"
    .byte 0x96,0,0,0,0,0,0,0,0,0,0
    .byte 0            @ checksum, filled in by fix.py
    .byte 0,0
reset:
    mov r0,#0x12
    msr cpsr_c,r0
    ldr sp,=0x03007FA0
    mov r0,#0x1F
    msr cpsr_c,r0
    ldr sp,=0x03007D00
    ldr r0,=0x04000204
    ldr r1,=0x4317     @ fast cartridge timing with prefetch
    strh r1,[r0]
    ldr r0,=__iwram_lma
    ldr r1,=__iwram_start
    ldr r2,=__iwram_end
1:  cmp r1,r2
    ldrlo r3,[r0],#4
    strlo r3,[r1],#4
    blo 1b
    ldr r1,=__bss_start
    ldr r2,=__bss_end
    mov r3,#0
2:  cmp r1,r2
    strlo r3,[r1],#4
    blo 2b
    ldr r1,=__ewram_start
    ldr r2,=__ewram_end
3:  cmp r1,r2
    strlo r3,[r1],#4
    blo 3b
    ldr r0,=main
    mov lr,pc
    bx r0
4:  b 4b
    .ltorg
    .section .rodata
    .global save_id
    .balign 4
save_id: .ascii "SRAM_V113\0\0\0"
