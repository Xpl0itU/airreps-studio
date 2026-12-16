/*
 * fn_081e4f84 — S705 CM4 image, flash 0x081e4f84, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r0, .L81e4f8a_081e4f84
 *   .L81e4f86_081e4f84:
 *   b.w ext_08301ad8
 *   .L81e4f8a_081e4f84:
 *   movs r0, #1
 *   b .L81e4f86_081e4f84
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ad8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4f84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        a0 = 1;
    }
    return ext_08301ad8(a0, a1, a2, a3);
}
