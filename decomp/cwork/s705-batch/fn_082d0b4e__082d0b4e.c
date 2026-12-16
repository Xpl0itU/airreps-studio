/*
 * fn_082d0b4e — S705 CM4 image, flash 0x082d0b4e, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r1]
 *   add r3, r1
 *   mov r2, r0
 *   strb r2, [r3, #4]
 *   movs r2, #4
 *   strb r2, [r3, #6]
 *   movs r2, #0
 *   mov r0, r1
 *   strb r2, [r3, #7]
 *   movs r1, #6
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d0b4e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    r3 = r3 + a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint8_t)a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 6) = 4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = 0;
    return ext_082cd418(a1, 6, 0, a3);
}
