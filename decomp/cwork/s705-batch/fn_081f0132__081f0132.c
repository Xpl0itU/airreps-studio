/*
 * fn_081f0132 — S705 CM4 image, flash 0x081F0132, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081effc4
 *   cbz r0, .L81f0144_081f0132
 *   bl ext_081effc4
 *   subs r0, #0xff
 *   it ne
 *   movne r0, #1
 * .L81f0144_081f0132:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081effc4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f0132(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081effc4(a0, a1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    r0 = ext_081effc4(r0, a1, a2, a3);
    r0 = r0 - 0xff;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
