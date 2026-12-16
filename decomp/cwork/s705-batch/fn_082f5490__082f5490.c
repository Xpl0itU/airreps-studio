/*
 * fn_082f5490 — S705 CM4 image, flash 0x082f5490, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [r3]
 *   cbz r0, .L82f54a0_082f5490
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   b.w ext_08301448
 * .L82f54a0_082f5490:
 *   bx lr
 *   .word 0x14246df4  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301448(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f5490(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x14246df4;
    if (r0 == 0) {
        return r0;
    }
    return ext_08301448(r0, 0, 0, 0);
}
