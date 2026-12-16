/*
 * fn_081d9250 — S705 CM4 image, flash 0x081d9250, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr.w r3, [r3, #0xc4]
 *   movs r0, #2
 *   cbz r3, .L81d925c_081d9250
 *   bx r3
 *   .L81d925c_081d9250:
 *   b.w ext_08301258
 *   .word 0x1420a518  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301258(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9250(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0x1420a518;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xc4);
    r0 = 2;
    if (r3 == 0)
        return ext_08301258(r0, r1, r2, r3);
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
}
