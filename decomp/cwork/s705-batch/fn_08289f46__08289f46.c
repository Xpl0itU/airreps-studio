/*
 * fn_08289f46 — S705 CM4 image, flash 0x08289f46, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #0x19
 *   bl ext_082766b8
 *   cbz r0, .L8289f54_08289f46
 *   ldrh.w r0, [r0, #0x76]
 * .L8289f54_08289f46:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082766b8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08289f46(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082766b8(a0, 0x19, a2, a3);
    if (r0 != 0)
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x76);
    return r0;
}
