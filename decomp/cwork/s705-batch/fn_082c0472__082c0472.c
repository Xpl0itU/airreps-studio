/*
 * fn_082c0472 — S705 CM4 image, flash 0x082c0472, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r2, [r1]
 *   orn.w r0, r0, #1
 *   strb r0, [r2, r1]
 *   ldrh r2, [r1]
 *   add r2, r1
 *   mov r3, r1
 *   movs r1, #0x18
 *   strb r1, [r2, #1]
 *   mov r0, r3
 *   movs r1, #1
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c0472(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2, r3;
    r2 = *(uint16_t *)(uintptr_t)r1;
    r0 = r0 | ~1u;
    *(uint8_t *)(uintptr_t)(r2 + r1) = (uint8_t)r0;
    r2 = *(uint16_t *)(uintptr_t)r1;
    r2 = r2 + r1;
    r3 = r1;
    r1 = 0x18;
    *(uint8_t *)(uintptr_t)(r2 + 1) = (uint8_t)r1;
    r0 = r3;
    r1 = 1;
    return ext_082cd418(r0, r1, r2, r3);
}
