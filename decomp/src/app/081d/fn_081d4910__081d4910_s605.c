/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d4910 — S605 CM4 image, flash 0x081D4910, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d4910__081d4910.c.
 *
 * Original disassembly:
 *   cbz r0, .L81d491e_081d4910
 *   movs r3, #0
 *   .L81d4914_081d4910:
 *   movs r2, #9
 *   movs r1, #3
 *   movs r0, #0x12
 *   b.w ext_081d1588
 *   .L81d491e_081d4910:
 *   movs r3, #3
 *   b .L81d4914_081d4910
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d4910(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 == 0) {
        r3 = 3;
    } else {
        r3 = 0;
    }
    return ext_081d1588(0x12, 3, 9, r3);
}
