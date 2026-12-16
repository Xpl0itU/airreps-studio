/*
 * fn_08236ac8 — S705 CM4 image, flash 0x08236ac8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8236ad8_08236ac8
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   movw.w r0, #0x307
 *   b.w ext_081d9428
 * .L8236ad8_08236ac8:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08236ac8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return ext_081d9428(0x307, 0, 0, 0);
}
