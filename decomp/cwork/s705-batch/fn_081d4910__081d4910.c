/*
 * fn_081d4910 — S705 CM4 image, flash 0x081d4910, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L81d491e_081d4910
 *   movs r3, #0
 *   .L81d4914_081d4910:
 *   movs r2, #9
 *   movs r1, #3
 *   movs r0, #0x12
 *   b.w ext_081d1588
 *   .L81d491e_081d4910:
 *   movs r3, #3
 *   b .L81d4914_081d4910
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d4910(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 == 0) {
        r3 = 3;
    } else {
        r3 = 0;
    }
    return ext_081d1588(0x12, 3, 9, r3);
}
