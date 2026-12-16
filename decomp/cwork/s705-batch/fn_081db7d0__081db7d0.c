/*
 * fn_081db7d0 — S705 CM4 image, flash 0x081DB7D0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081db7bc
 *   rsb.w r0, r0, #0x40
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081db7bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081db7d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081db7bc(a0, a1, a2, a3);
    return 0x40 - r0;
}
