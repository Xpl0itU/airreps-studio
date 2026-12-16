/*
 * fn_08258ed8 — S705 CM4 image, flash 0x08258ed8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r0
 *   cbz r0, .L8258ee8_08258ed8
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [r3]
 *   movs r2, #7
 *   adds r0, #0x11
 *   b.w ext_08301508
 *   .L8258ee8_08258ed8:
 *   bx lr
 *   .word 0x1423ae24  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08258ed8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = a0;
    uint32_t r2, r3;
    if (r0 == 0) return r0;
    r3 = 0x1423ae24u;
    r0 = *(uint32_t *)(uintptr_t)0x1423ae24;
    r2 = 7;
    r0 = r0 + 0x11;
    return ext_08301508(r0, r1, r2, r3);
}
