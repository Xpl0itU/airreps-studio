/*
 * fn_08283f28 — S705 CM4 image, flash 0x08283f28, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L8283f36_08283f28
 *   cbz r0, .L8283f36_08283f28
 *   ldrh r0, [r0, #4]
 *   b.w ext_08283f04
 * .L8283f36_08283f28:
 *   bx lr
 *   .word 0x142413e5  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283f04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08283f28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x142413e5;
    if (r3 == 0)
        goto L8283f36_08283f28;
    if (r0 == 0)
        goto L8283f36_08283f28;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    return ext_08283f04(r0, a1, a2, a3);
L8283f36_08283f28:
    return r0;
}
