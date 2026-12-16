/*
 * fn_081de308 — S705 CM4 image, flash 0x081DE308, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   movw.w r3, #0x586a
 *   str r3, [r4, #0x68]
 *   bl ext_081de110
 *   movw.w r3, #0x9136
 *   str r3, [r4, #0x68]
 *   pop.w {r4, lr}
 *   b.w ext_081de110
 *   .word 0xa2080000  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de110(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de308(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0xa2080000;
    uint32_t r3 = 0x586a;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x68) = r3;
    uint32_t r0 = ext_081de110(a0, a1, a2, r3);
    r3 = 0x9136;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x68) = r3;
    return ext_081de110(r0, a1, a2, r3);
}
