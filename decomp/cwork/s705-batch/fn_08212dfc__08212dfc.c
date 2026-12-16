/*
 * fn_08212dfc — S705 CM4 image, flash 0x08212dfc, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08212ea4
 *   cbz r0, .L8212e06_08212dfc
 *   ldrh r0, [r0, #0x12]
 * .L8212e06_08212dfc:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08212ea4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08212dfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08212ea4(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x12);
    }
    return r0;
}
