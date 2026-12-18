/*
 * fn_082b5ae8 — S605 CM4 image, flash 0x082B5AE8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r4, #0
 *   str.w r4, [r7, #0x1b8]
 *   movs r2, #0x28
 *   mov r1, r4
 *   add.w r0, r7, #0x140
 *   bl ext_08264998
 *   b ext_082b59fc
 */
#include <stdint.h>
#include <stddef.h>
extern uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082b59fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b5ae8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r7 = 0;
    r4 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r7 + 0x1b8) = r4;
    a2 = 0x28;
    a1 = r4;
    a0 = r7 + 0x140;
    ext_08264998(a0, a1, a2, a3);
    return ext_082b59fc(a0, a1, a2, a3);
}
