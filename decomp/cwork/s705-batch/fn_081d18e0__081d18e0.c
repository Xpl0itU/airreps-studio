/*
 * fn_081d18e0 — S705 CM4 image, flash 0x081d18e0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   ite ls
 *   movls r3, #1
 *   movhi r3, #3
 *   movs r2, #0
 *   movs r1, #7
 *   mov.w r0, #0x10c
 *   b.w ext_081d1588
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d18e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 <= 1u) {
        r3 = 1;
    } else {
        r3 = 3;
    }
    return ext_081d1588(0x10c, 7, 0, r3);
}
