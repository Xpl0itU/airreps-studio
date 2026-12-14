/*
 * fn_08275ff8 — S865 CM4 image, flash 0x08275ff8, 36 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   movs r2, #0
 *   mov r4, r0
 *   mov r5, r1
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   bl ext_081fc2e4
 *   mov r1, r5
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_08275f1c
 *   .word 0x0830f803  @ pool +0x1c
 *   .word 0x0604c2f1  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275f1c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08275ff8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = 0x0830f803u; /* ldr r0, [pc, #0x10] — literal pool value */
    uint32_t r1 = 0x0604c2f1u; /* ldr r1, [pc, #0x14] — literal pool value */

    (void)ext_081fc2e4(r0, r1, 0, a3);
    return ext_08275f1c(r4, r5, a2, a3);
}
