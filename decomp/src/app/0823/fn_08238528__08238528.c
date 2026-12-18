/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08238528 — S605 CM4 image, flash 0x08238528, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08238528__08238528.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   ldrh r0, [r3]
 *   bl ext_08238460
 *   ldr r3, [pc, #0x10]
 *   ldrh r0, [r3]
 *   pop.w {r3, lr}
 *   b.w ext_08238460
 *   .word 0x14207482  @ pool +0x18
 *   .word 0x14207480  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08238460(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08238528(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14207482;
    uint32_t r0 = *(uint16_t *)(uintptr_t)r3;
    (void)ext_08238460(r0, a1, a2, r3);
    r3 = 0x14207480;
    r0 = *(uint16_t *)(uintptr_t)r3;
    return ext_08238460(r0, a1, a2, r3);
}
