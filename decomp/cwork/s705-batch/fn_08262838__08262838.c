/*
 * fn_08262838 — S705 CM4 image, flash 0x08262838, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   and.w r3, r1, #0xff
 *   mov r1, r2
 *   push.w {r0, lr}
 *   orr.w r2, r3, r3, lsl #8
 *   orr.w r2, r2, r2, lsl #16
 *   bl ext_08262866
 *   pop.w {r0, lr}
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262866(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08262838(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r3 = r1 & 0xff;
    r1 = r2;
    r2 = r3 | (r3 << 8);
    r2 = r2 | (r2 << 16);
    (void)ext_08262866(r0, r1, r2, r3);
    return r0;
}
