/*
 * fn_0825065c — S705 CM4 image, flash 0x0825065c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrb r0, [r3]
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0x14207844  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825065c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14207844;
    uint32_t r0 = *(uint8_t *)(uintptr_t)r3;
    r3 = r0 - 1;
    uint32_t carry = (r3 == 0) ? 1u : 0u;
    r0 = (0u - r3) + r3 + carry;
    return r0;
}
