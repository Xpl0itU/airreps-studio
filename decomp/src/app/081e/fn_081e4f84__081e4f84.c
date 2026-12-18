/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e4f84 — S705 CM4 image, flash 0x081E4F84, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e4f84__081e4f84.c.
 *
 * Original disassembly:
 *   cbnz r0, .L81e4f8a_081e4f84
 *   .L81e4f86_081e4f84:
 *   b.w ext_08301ad8
 *   .L81e4f8a_081e4f84:
 *   movs r0, #1
 *   b .L81e4f86_081e4f84
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ad8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4f84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        a0 = 1;
    }
    return ext_08301ad8(a0, a1, a2, a3);
}
