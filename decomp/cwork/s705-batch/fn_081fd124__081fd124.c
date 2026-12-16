/*
 * fn_081fd124 — S705 CM4 image, flash 0x081fd124, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #0x1a
 *   bl ext_081cc444
 *   pop.w {r3, lr}
 *   movs r0, #0x1d
 *   b.w ext_081cc444
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cc444(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd124(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081cc444(0x1a, a1, a2, a3);
    return ext_081cc444(0x1d, a1, a2, a3);
}
