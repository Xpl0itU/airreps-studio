/*
 * fn_08289f3c — S705 CM4 image, flash 0x08289f3c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   adds r0, #0x60
 *   bl ext_08276384
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08276384(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08289f3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08276384(a0 + 0x60, a1, a2, a3);
}
