/*
 * fn_081ebdf4 — S705 CM4 image, flash 0x081ebdf4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0xf
 *   bhi .L81ebe00_081ebdf4
 *   ldr r3, [pc, #0x14]
 *   str.w r1, [r3, r0, lsl #2]
 *   bx lr
 * .L81ebe00_081ebdf4:
 *   ldr r1, [pc, #0x10]
 *   movw.w r2, #0x355
 *   add.w r0, r1, #0x3a
 *   b.w ext_08264098
 *   .word 0x14231164  @ pool +0x1c
 *   .word 0x0602071b  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebdf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 0xf) {
        *(uint32_t *)((uint8_t *)(uintptr_t)0x14231164 + (a0 << 2)) = a1;
        return a0;
    }
    uint32_t r1 = 0x0602071b;
    uint32_t r2 = 0x355;
    uint32_t r0 = r1 + 0x3a;
    return ext_08264098(r0, r1, r2, a3);
}
