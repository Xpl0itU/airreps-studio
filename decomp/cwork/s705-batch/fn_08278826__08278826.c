/*
 * fn_08278826 — S705 CM4 image, flash 0x08278826, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   adds r0, #4
 *   .L8278828_08278826:
 *   ldr r0, [r0]
 *   cbz r0, .L8278832_08278826
 *   ldrh r3, [r0, #0x16]
 *   cmp r3, r1
 *   bne .L8278828_08278826
 *   .L8278832_08278826:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08278826(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 + 4;
L8278828_08278826:
    r0 = *(uint32_t *)(uintptr_t)r0;
    if (r0 == 0) {
        return r0;
    }
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x16);
    if (r3 != a1) {
        goto L8278828_08278826;
    }
    return r0;
}
