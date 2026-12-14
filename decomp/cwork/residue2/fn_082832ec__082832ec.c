/*
 * fn_082832ec — S865 CM4 image, flash 0x082832ec, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   cbz r0, .L82832f6_082832ec
 *   b.w ext_081fc658
 * .L82832f6_082832ec:
 *   bx lr
 *   .word 0x142418c0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc658(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082832ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142418c0u; /* ldr r3, [pc, #8] — literal pool value */
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);

    if (r0 == 0) {
        goto L82832f6_082832ec;
    }
    return ext_081fc658(r0, a1, a2, r3);

L82832f6_082832ec:
    return r0;
}
