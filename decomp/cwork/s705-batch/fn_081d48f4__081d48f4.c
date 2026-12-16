/*
 * fn_081d48f4 — S705 CM4 image, flash 0x081d48f4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movw.w r3, #0xd48
 *   cmp r0, r3
 *   bls .L81d490a_081d48f4
 *   movs r3, #0
 *   .L81d48fe_081d48f4:
 *   movs r2, #0xf
 *   movs r1, #1
 *   movw.w r0, #0x202
 *   b.w ext_081d1588
 *   .L81d490a_081d48f4:
 *   movs r3, #1
 *   b .L81d48fe_081d48f4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d48f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 <= 0xd48u) {
        r3 = 1;
    } else {
        r3 = 0;
    }
    return ext_081d1588(0x202, 1, 0xf, r3);
}
