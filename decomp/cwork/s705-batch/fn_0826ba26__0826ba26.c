/*
 * fn_0826ba26 — S705 CM4 image, flash 0x0826ba26, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   bl ext_0826b9a4
 *   cbz r0, .L826ba32_0826ba26
 *   ldrh r0, [r0, #2]
 * .L826ba32_0826ba26:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826b9a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826ba26(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0826b9a4(a0, a1, 1, a3);

    if (r0 != 0)
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 2);
    return r0;
}
