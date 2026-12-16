/*
 * fn_0827f564 — S705 CM4 image, flash 0x0827f564, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   cbz r0, .L827f56e_0827f564
 *   b.w ext_081fc638
 * .L827f56e_0827f564:
 *   bx lr
 *   .word 0x142413dc  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc638(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f564(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142413dc;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0) {
        goto L827f56e_0827f564;
    }
    return ext_081fc638(r0, a1, a2, a3);
L827f56e_0827f564:
    return r0;
}
