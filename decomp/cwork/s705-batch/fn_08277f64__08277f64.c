/*
 * fn_08277f64 — S705 CM4 image, flash 0x08277f64, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   add.w r1, r0, #9
 *   movs r0, #0
 *   bl ext_0827dd68
 *   adds r0, #9
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827dd68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08277f64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 + 9;
    uint32_t r0 = ext_0827dd68(0, r1, a2, a3);
    return r0 + 9;
}
