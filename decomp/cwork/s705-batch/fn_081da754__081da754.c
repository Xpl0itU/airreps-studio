/*
 * fn_081da754 — S705 CM4 image, flash 0x081DA754, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   bl ext_081da740
 *   ldr r3, [r1, #8]
 *   subs r0, r3, r0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081da740(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081da754(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = ext_081da740(a0, r1, a2, a3);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 8);
    return r3 - r0;
}
