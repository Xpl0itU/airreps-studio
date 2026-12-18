/*
 * fn_082343dc — S605 CM4 image, flash 0x082343DC, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r3, [sp, #7]
 *   strb r3, [r4, #1]
 *   ldrh.w r3, [sp, #8]
 *   b ext_08234350
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08234350(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082343dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t *sp = (uint8_t *)0;
    uint32_t r4 = 0;
    uint32_t r3;
    r3 = *(uint8_t *)((uint8_t *)sp + 7);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)sp + 8);
    return ext_08234350(a0, a1, a2, r3);
}
