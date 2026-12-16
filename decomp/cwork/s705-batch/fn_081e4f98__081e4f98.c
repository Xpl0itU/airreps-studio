/*
 * fn_081e4f98 — S705 CM4 image, flash 0x081e4f98, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   movs r1, #0
 *   ldr r0, [r3]
 *   bl ext_08301468
 *   cbz r0, .L81e4fb0_081e4f98
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   b.w ext_082639c4
 *   .L81e4fb0_081e4f98:
 *   pop {r3, pc}
 *   .word 0x14206ea8  @ pool +0x1c
 *   .word 0x083066ee  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082639c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301468(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4f98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206ea8u;
    uint32_t r1 = 0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    r0 = ext_08301468(r0, r1, a2, r3);
    if (r0 == 0) {
        return 0;
    }
    r3 = a3;
    return ext_082639c4(0x083066eeu, r1, a2, r3);
}
