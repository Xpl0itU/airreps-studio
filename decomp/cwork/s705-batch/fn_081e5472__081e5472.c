/*
 * fn_081e5472 — S705 CM4 image, flash 0x081e5472, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081cf2d0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf2d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5472(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081cf2d0(a0, a1, a2, a3);
}
