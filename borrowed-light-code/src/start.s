.section .init,"ax"
.arm
.global _start
_start: b go
.space 0xBC
go: ldr sp,=0x03007F00
 ldr r0,=__data_load
 ldr r1,=__data_start
 ldr r2,=__data_end
1: cmp r1,r2
 ldrlo r3,[r0],#4
 strlo r3,[r1],#4
 blo 1b
 ldr r1,=__bss_start
 ldr r2,=__bss_end
 mov r3,#0
2: cmp r1,r2
 strlo r3,[r1],#4
 blo 2b
 ldr r0,=main
 mov lr,pc
 bx r0
.ltorg
.section .assets,"a"










.balign 4
.macro inc n f
 .balign 4
 .global \n
 \n: .incbin "build/d/\f"
 .balign 4
 .global \n\()_end
 \n\()_end:
.endm
inc objpal objpal.bin
inc fxgfx fx.bin
inc logogfx logo.bin
inc logopal logopal.bin
.include "src/sprites.s"
.include "src/areas.s"
.include "src/lands.s"
.include "src/rooms.s"
.include "src/maps.s"
.irp k,battle,title,win,lose,fight,rim,home,tower,grey,hollow,crown,lamp,final,sunrise
inc m_\k \k\().pcm
.endr
.irp k,tick,ok,no,ready,slash,heavy,spark,heal,flare,dark,steam,drain,boom,level,guard,heart,breath,sting,door,step,walk,glitch,v1a,v1b,v2a,v2b,v3a,v3b,v4a,v4b,v5a,v5b,v6a,v6b,v7a,v7b
inc s_\k s_\k\().pcm
.endr
.global saveid
saveid: .ascii "SRAM_V113\0\0\0"
