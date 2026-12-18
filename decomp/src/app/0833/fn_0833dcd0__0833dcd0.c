/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833dcd0 — S705 CM4 image, flash 0x0833DCD0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833dcd0__0833dcd0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0835e4c0
 *   bl ext_0835e7f0
 *   pop.w {r3, lr}
 *   ldr r0, [r0]
 *   b.w ext_0833e420
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833e420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e4c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e7f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833dcd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0835e4c0(a0, a1, a2, a3);
    r0 = ext_0835e7f0(r0, a1, a2, a3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
    return ext_0833e420(r0, a1, a2, a3);
}
