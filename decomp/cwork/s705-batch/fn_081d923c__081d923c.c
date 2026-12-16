/*
 * fn_081d923c — S705 CM4 image, flash 0x081d923c, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   mov.w r0, #0x208
 *   bl ext_082e2848
 *   add.w r0, r0, #0x118
 *   str r0, [r4, #0x1c]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e2848(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d923c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r4 = r0;
    r0 = 0x208;
    r0 = ext_082e2848(r0, r1, r2, r3);
    r0 = r0 + 0x118;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = r0;
    return r0;
}
