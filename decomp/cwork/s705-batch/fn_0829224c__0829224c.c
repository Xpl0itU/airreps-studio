/*
 * fn_0829224c — S705 CM4 image, flash 0x0829224c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08271534
 *   mov r2, r0
 *   cbz r0, .L8292264_0829224c
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [r3]
 *   pop.w {r3, lr}
 *   b.w ext_0827e16a
 * .L8292264_0829224c:
 *   pop {r3, pc}
 *   .word 0x14241458  @ pool +0x1c
 *   .word 0x08291361  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271534(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827e16a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829224c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = ext_08271534(a0, a1, a2, a3);
    uint32_t r0;
    if (r2 == 0) {
        return 0;
    }
    r0 = *(uint32_t *)(uintptr_t)0x14241458;
    return ext_0827e16a(r0, 0x08291361, r2, a3);
}
