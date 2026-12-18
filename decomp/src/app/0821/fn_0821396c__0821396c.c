/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0821396c — S605 CM4 image, flash 0x0821396C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821396c__0821396c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   bl ext_08305298
 *   ldr r3, [pc, #0xc]
 *   movs r2, #0
 *   str r2, [r3]
 *   pop {r3, pc}
 *   .word 0x0607687a  @ pool +0x14
 *   .word 0x083353c8  @ pool +0x18
 *   .word 0x14233328  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821396c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0x0607687au;
    uint32_t r0 = 0x083353c8u;
    r0 = ext_08305298(r0, r1, r2, a3);
    uint32_t r3 = 0x14233328u;
    r2 = 0;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return r0;
}
