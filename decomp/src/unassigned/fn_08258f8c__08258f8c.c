/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08258f8c — S705 CM4 image, flash 0x08258F8C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08258f8c__08258f8c.c.
 *
 * Original disassembly:
 *   movs r1, #1
 *   orr.w r1, r1, r0, lsl #8
 *   movs r0, #0x3b
 *   b.w ext_082407d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082407d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08258f8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = 1;
    r1 = r1 | (r0 << 8);
    r0 = 0x3b;
    return ext_082407d4(r0, r1, r2, r3);
}
