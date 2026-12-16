/*
 * fn_0821f750 — S705 CM4 image, flash 0x0821f750, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   movs r3, #0
 *   add r2, sp, #4
 *   movs r1, #8
 *   str r3, [sp, #4]
 *   bl ext_0821ece8
 *   ldr r0, [sp, #4]
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   mov r2, r1
 *   movs r1, #4
 *   b.w ext_0821ef14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ece8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ef14(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f750(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot = a1;
    uint32_t r3 = 0;
    uint32_t r2 = (uint32_t)(uintptr_t)&slot;
    uint32_t r1 = 8;
    slot = r3;
    (void)ext_0821ece8(a0, r1, r2, r3);
    uint32_t r0 = slot;
    r2 = r1;
    r1 = 4;
    if (0) {
        return ext_0821ef14(r0, r1, r2, r3);
    }
    return r0;
}
