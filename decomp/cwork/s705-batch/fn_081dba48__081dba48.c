/*
 * fn_081dba48 — S705 CM4 image, flash 0x081dba48, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   ldr r3, [r2]
 *   cbz r0, .L81dba58_081dba48
 *   orr.w r3, r3, #0x600
 * .L81dba54_081dba48:
 *   str r3, [r2]
 *   bx lr
 * .L81dba58_081dba48:
 *   bic.w r3, r3, #0x600
 *   b .L81dba54_081dba48
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dba48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)(uintptr_t)r2;
    if (a0 == 0) {
        r3 = r3 & ~0x600u;
    } else {
        r3 = r3 | 0x600u;
    }
    *(uint32_t *)(uintptr_t)r2 = r3;
    return a0;
}
