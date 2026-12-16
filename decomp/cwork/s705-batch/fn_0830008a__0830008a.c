/*
 * fn_0830008a — S705 CM4 image, flash 0x0830008a, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   movs r1, #1
 *   bl ext_082ffed8
 *   movs r2, #1
 *   str r4, [r0, #0x14]
 *   str r2, [r0, #0x10]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ffed8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0830008a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_082ffed8(a0, 1, a2, a3);
    uint32_t r2 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14) = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x10) = r2;
    return r0;
}
