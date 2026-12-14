/*
 * fn_08346dfc — S865 CM4 image, flash 0x08346dfc, 14 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8346e04_08346dfc
 *   ldrh.w r0, [r0, #-0x4]
 *   bx lr
 * .L8346e04_08346dfc:
 *   movw.w r0, #0xffff
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08346dfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L8346e04_08346dfc;
    }
    return *(uint16_t *)((uint8_t *)(uintptr_t)a0 - 4);

L8346e04_08346dfc:
    return 0xffff;
}
