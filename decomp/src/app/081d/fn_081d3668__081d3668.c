/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d3668 — S705 CM4 image, flash 0x081D3668, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d3668__081d3668.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldr r0, [r3]
 *   b.w ext_081cd36a
 *   .word 0x14209e90  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd36a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d3668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14209e90u;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    return ext_081cd36a(r0, a1, a2, r3);
}
