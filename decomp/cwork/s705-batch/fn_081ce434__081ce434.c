/*
 * fn_081ce434 — S705 CM4 image, flash 0x081ce434, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   bhi .L81ce43e_081ce434
 *   uxtb r0, r0
 *   b.w ext_081ce3d8
 * .L81ce43e_081ce434:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ce3d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ce434(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 1u) {
        return a0;
    }
    return ext_081ce3d8(a0 & 0xffu, a1, a2, a3);
}
