/*
 * fn_0828dcd8 — S705 CM4 image, flash 0x0828dcd8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L828dce4_0828dcd8
 *   ldrh r3, [r0, #0x24]
 *   asr.w r1, r3, r1
 *   and.w r0, r1, #1
 * .L828dce4_0828dcd8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828dcd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    (void)a2;
    (void)a3;
    if (r0 != 0) {
        uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x24);
        uint32_t r1 = (uint32_t)((int32_t)r3 >> a1);
        r0 = r1 & 1;
    }
    return r0;
}
