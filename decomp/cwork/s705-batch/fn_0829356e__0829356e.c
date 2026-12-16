/*
 * fn_0829356e — S705 CM4 image, flash 0x0829356e, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082e2a60
 *   bl ext_081cb184
 *   strb r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_082e2a60
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e2a60(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829356e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = r0;

    r0 = ext_082e2a60(r0, r1, r2, r3);
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(uint8_t *)(uintptr_t)r4 = (uint8_t)r0;
    return ext_082e2a60(r0, r1, r2, r3);
}
