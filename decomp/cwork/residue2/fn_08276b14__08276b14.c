/*
 * fn_08276b14 — S865 CM4 image, flash 0x08276b14, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082757dc
 *   cbz r0, .L8276b1e_08276b14
 *   ldrh r0, [r0, #4]
 * .L8276b1e_08276b14:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082757dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08276b14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082757dc(a0, a1, a2, a3);

    if (r0 == 0) {
        goto L8276b1e_08276b14;
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);

L8276b1e_08276b14:
    return r0;
}
