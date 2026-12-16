/*
 * fn_081d0eb8 — S705 CM4 image, flash 0x081d0eb8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bne .L81d0ec0_081d0eb8
 *   b.w ext_081d0c84
 * .L81d0ec0_081d0eb8:
 *   b.w ext_081d0d3c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0c84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0d3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0eb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 2) {
        return ext_081d0c84(a0, a1, a2, a3);
    }
    return ext_081d0d3c(a0, a1, a2, a3);
}
