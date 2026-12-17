/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0821add0 — S605 CM4 image, flash 0x0821ADD0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821add0__0821add0.c.
 *
 * Original disassembly:
 *   cmp r2, #0
 *   ite ne
 *   movne r3, r1
 *   moveq r3, #0
 *   str r3, [r0, #8]
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #8]
 *   movs r2, #1
 *   b.w ext_08305298
 *   .word 0x0607dea5  @ pool +0x14
 *   .word 0x083353c8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821add0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = (a2 != 0) ? a1 : 0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r3;
    return ext_08305298(0x083353c8u, 0x0607dea5u, 1u, r3);
}
