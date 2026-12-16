/*
 * fn_08237e38 — S705 CM4 image, flash 0x08237e38, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   mov r1, r0
 *   str r0, [sp, #4]
 *   movs r0, #1
 *   bl ext_08237898
 *   bl ext_08237690
 *   ldr r1, [sp, #4]
 *   movs r0, #8
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_08237844
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08237690(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08237844(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08237898(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08237e38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t slot4;
    r1 = r0;
    slot4 = r0;
    r0 = 1u;
    r0 = ext_08237898(r0, r1, r2, r3);
    r0 = ext_08237690(r0, r1, r2, r3);
    r1 = slot4;
    r0 = 8u;
    return ext_08237844(r0, r1, r2, r3);
}
