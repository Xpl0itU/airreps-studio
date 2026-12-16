/*
 * fn_081dca48 — S705 CM4 image, flash 0x081dca48, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   lsls r0, r0, #4
 *   ldr r3, [r2, #0x34]
 *   cbz r1, .L81dca58_081dca48
 *   orrs r3, r0
 * .L81dca54_081dca48:
 *   str r3, [r2, #0x34]
 *   bx lr
 * .L81dca58_081dca48:
 *   bic.w r3, r3, r0
 *   b .L81dca54_081dca48
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dca48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = a0 << 4;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x34);
    if (a1 == 0) {
        r3 = r3 & ~r0;
    } else {
        r3 = r3 | r0;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x34) = r3;
    return r0;
}
