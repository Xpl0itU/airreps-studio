/*
 * fn_0820e5b4 — S705 CM4 image, flash 0x0820e5b4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x10
 *   push {r4, lr}
 *   mov r4, r0
 *   bls .L820e5c8_0820e5b4
 *   ldr r1, [pc, #0xc]
 *   movs r2, #0xc3
 *   add.w r0, r1, #0x48
 *   bl ext_08264098
 *   0e5c8_0820e5b4:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x060720fe  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e5b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1, r2, r3 = a3, r4;
    r4 = r0;
    if (r0 <= 0x10) goto L820e5c8_0820e5b4;
    r1 = 0x060720fe;
    r2 = 0xc3;
    r0 = r1 + 0x48;
    (void)ext_08264098(r0, r1, r2, r3);
L820e5c8_0820e5b4:
    r0 = r4;
    return r0;
}
