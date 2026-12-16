/*
 * fn_081d4bb8 — S705 CM4 image, flash 0x081d4bb8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, r1
 *   blt .L81d4bc4_081d4bb8
 *   cmp r0, r2
 *   mov r1, r0
 *   it ge
 *   movge r1, r2
 *   .L81d4bc4_081d4bb8:
 *   mov r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d4bb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((int32_t)a0 < (int32_t)a1) {
        return a1;
    }
    uint32_t r1 = a0;
    if ((int32_t)a0 >= (int32_t)a2) {
        r1 = a2;
    }
    return r1;
}
