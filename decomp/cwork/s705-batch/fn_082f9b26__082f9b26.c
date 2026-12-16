/*
 * fn_082f9b26 — S705 CM4 image, flash 0x082f9b26, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movw.w r3, #0x7fff
 *   cmp r0, r3
 *   beq .L82f9b3a_082f9b26
 *   movs r2, #3
 *   bl ext_082f8144
 *   sxtb r0, r0
 * .L82f9b38_082f9b26:
 *   pop {r3, pc}
 * .L82f9b3a_082f9b26:
 *   movs r0, #0
 *   b .L82f9b38_082f9b26
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f8144(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f9b26(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x7fff;
    if (r0 == r3) {
        return 0;
    }
    uint32_t r2 = 3;
    r0 = ext_082f8144(r0, a1, r2, r3);
    return (uint32_t)(int32_t)(int8_t)r0;
}
