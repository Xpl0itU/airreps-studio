/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835a724 — S705 CM4 image, flash 0x0835A724, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835a724__0835a724.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   add.w r0, r0, r0, lsl #1
 *   add.w r0, r3, r0, lsl #2
 *   b.w ext_0833f3dc
 *   .word 0x142458c8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f3dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835a724(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2;
    uint32_t r3 = 0x142458c8;
    r0 = r0 + (r0 << 1);
    r0 = r3 + (r0 << 2);
    return ext_0833f3dc(r0, r1, r2, r3);
}
