/*
 * fn_081d0be4 — S705 CM4 image, flash 0x081d0be4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0xa
 *   itte ls
 *   ldrls r3, [pc, #8]
 *   ldrls.w r0, [r3, r0, lsl #2]
 *   ldrhi r0, [pc, #8]
 *   bx lr
 *   .word 0x08304a54  @ pool +0x10
 *   .word 0x00061a80  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d0be4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 0xau) {
        uint32_t r3 = 0x08304a54u;
        return *(uint32_t *)((uint8_t *)(uintptr_t)r3 + a0 * 4);
    }
    return 0x00061a80u;
}
