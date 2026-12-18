/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0834171a — S605 CM4 image, flash 0x0834171A, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834171a__0834171a.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   mov r5, r1
 *   movs r4, #0
 *   add r1, sp, #4
 *   str r4, [sp, #4]
 *   bl ext_0836274c
 *   cbnz r0, .L8341734_0834171a
 *   ldr r3, [sp, #4]
 *   str r3, [r5]
 *   movs r0, #1
 *   .L8341730_0834171a:
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .L8341734_0834171a:
 *   mov r0, r4
 *   b .L8341730_0834171a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0836274c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834171a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a1;
    uint32_t r4 = 0;
    uint32_t slot = r4;
    uint32_t r0 = ext_0836274c(a0, (uint32_t)(uintptr_t)&slot, a2, a3);
    if (r0 != 0u) {
        return r4;
    }
    uint32_t r3 = slot;
    *(uint32_t *)(uintptr_t)r5 = r3;
    return 1u;
}
