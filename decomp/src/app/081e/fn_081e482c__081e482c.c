/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e482c — S605 CM4 image, flash 0x081E482C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e482c__081e482c.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   bhi .L81e4836_081e482c
 *   uxtb r0, r0
 *   b.w ext_081cb794
 *   .L81e4836_081e482c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb794(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e482c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 2) {
        return a0;
    }
    return ext_081cb794(a0 & 0xffu, a1, a2, a3);
}
