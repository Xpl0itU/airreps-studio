/*
 * fn_082adb7c — S705 CM4 image, flash 0x082adb7c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr.w r0, [r3, #0x374]
 *   add.w r3, r3, #0x370
 *   subs r0, r0, r3
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .word 0x14241f20  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082adb7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241f20;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x374);
    r3 = r3 + 0x370;
    r0 = r0 - r3;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
