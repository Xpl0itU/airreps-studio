/*
 * fn_082c03ca — S705 CM4 image, flash 0x082c03ca, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r2, [r1]
 *   mov r3, r1
 *   orr.w r0, r0, #0x20
 *   add r1, r2
 *   strb r0, [r3, r2]
 *   movs r2, #0x10
 *   strb r2, [r1, #1]
 *   mov r0, r3
 *   movs r1, #1
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c03ca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2, r3;
    r2 = *(uint16_t *)(uintptr_t)r1;
    r3 = r1;
    r0 = r0 | 0x20u;
    r1 = r1 + r2;
    *(uint8_t *)(uintptr_t)(r3 + r2) = (uint8_t)r0;
    r2 = 0x10;
    *(uint8_t *)(uintptr_t)(r1 + 1) = (uint8_t)r2;
    r0 = r3;
    r1 = 1;
    return ext_082cd418(r0, r1, r2, r3);
}
