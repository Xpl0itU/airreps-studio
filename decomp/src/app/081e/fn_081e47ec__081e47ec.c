/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e47ec — S705 CM4 image, flash 0x081E47EC, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e47ec__081e47ec.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bhi .L81e47f6_081e47ec
 *   uxtb r0, r0
 *   b.w ext_081cb794
 *   .L81e47f6_081e47ec:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb794(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e47ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 2u) {
        return a0;
    }
    return ext_081cb794(a0 & 0xffu, a1, a2, a3);
}
