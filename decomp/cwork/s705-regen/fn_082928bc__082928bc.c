/*
 * fn_082928bc — S705 CM4 image, flash 0x082928BC, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrb r0, [r3, #9]
 *   subs r3, r0, #2
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0x14241458
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082928bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14241458;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)0x14241458 + 9);
    uint32_t r3v = r0 - 2u;
    uint32_t r0v;
    if (r0 >= 2u) {
        r0v = (r3v == 0u) ? 1u : 0u;
    } else {
        r0v = 0xFFFFFFFFu;
    }
    return r0v;
}
