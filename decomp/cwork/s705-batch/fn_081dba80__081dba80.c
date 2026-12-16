/*
 * fn_081dba80 — S705 CM4 image, flash 0x081dba80, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   lsls r2, r0, #0xc
 *   ldr r3, [r4, #0x34]
 *   orr.w r0, r2, r0, lsl #8
 *   cbz r1, .L81dba96_081dba80
 *   orrs r3, r0
 * .L81dba92_081dba80:
 *   str r3, [r4, #0x34]
 *   pop {r4, pc}
 * .L81dba96_081dba80:
 *   bic.w r3, r3, r0
 *   b .L81dba92_081dba80
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dba80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r4 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = a0 << 12;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x34);
    uint32_t r0 = r2 | (a0 << 8);
    if (a1 == 0) {
        r3 = r3 & ~r0;
    } else {
        r3 = r3 | r0;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x34) = r3;
    return r0;
}
