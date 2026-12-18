/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08219430 — S605 CM4 image, flash 0x08219430, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08219430__08219430.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   str r0, [sp]
 *   mov r4, r0
 *   ldr r3, [r5, #4]
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #2
 *   bl ext_08305298
 *   str r4, [r5, #4]
 *   add sp, #0xc
 *   pop {r4, r5, pc}
 *   .word 0x14233484  @ pool +0x1c
 *   .word 0x0607c22b  @ pool +0x20
 *   .word 0x083353c8  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08219430(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0x14233484u;
    uint32_t r4 = a0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    uint32_t r0 = ext_08305298(0x083353c8u, 0x0607c22bu, 2u, r3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r4;
    return r0;
}
