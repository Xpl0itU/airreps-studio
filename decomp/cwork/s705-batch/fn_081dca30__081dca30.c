/*
 * fn_081dca30 — S705 CM4 image, flash 0x081dca30, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   ldr r3, [r2, #0x34]
 *   cbz r1, .L81dca3e_081dca30
 *   orrs r0, r3
 * .L81dca3a_081dca30:
 *   str r0, [r2, #0x34]
 *   bx lr
 * .L81dca3e_081dca30:
 *   bic.w r0, r3, r0
 *   b .L81dca3a_081dca30
 *   .word 0x14206d88  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dca30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x34);
    uint32_t r0;
    if (a1 == 0) {
        r0 = r3 & ~a0;
    } else {
        r0 = a0 | r3;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x34) = r0;
    return r0;
}
