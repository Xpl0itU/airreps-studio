/*
 * fn_08253d24 — S705 CM4 image, flash 0x08253d24, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * ldr r0, [pc, #8]
 * ldrh r3, [r0, #4]
 * cmp r3, #0
 * it eq
 * moveq r0, #0
 * bx lr
 * .word 0x1423aba0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08253d24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x1423aba0;
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r3 == 0)
        r0 = 0;
    return r0;
}
