/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081feb7c — S705 CM4 image, flash 0x081FEB7C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081feb7c__081feb7c.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #0xc]
 *   movw.w r2, #0x80f
 *   add.w r1, r0, #0x5a
 *   adds r0, #0xad
 *   b.w ext_08264098
 *   .word 0x0605ef94  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081feb7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x0605ef94u, r1 = a1, r2 = a2, r3 = a3;
    r2 = 0x80fu;
    r1 = r0 + 0x5a;
    r0 = r0 + 0xad;
    return ext_08264098(r0, r1, r2, r3);
}
