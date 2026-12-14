/*
 * fn_082817f4 — S865 CM4 image, flash 0x082817f4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr.w r3, [r3, #0x164]
 *   cmp r3, r0
 *   bne .L8281802_082817f4
 *   b.w ext_0828176c
 * .L8281802_082817f4:
 *   bx lr
 *   .word 0x14241518  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828176c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082817f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241518u; /* ldr r3, [pc, #0xc] — literal pool value */

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x164);
    if (r3 != a0) {
        goto L8281802_082817f4;
    }
    return ext_0828176c(a0, a1, a2, a3);

L8281802_082817f4:
    return a0;
}
