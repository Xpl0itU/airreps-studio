/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d18e0 — S705 CM4 image, flash 0x081D18E0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d18e0__081d18e0.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   ite ls
 *   movls r3, #1
 *   movhi r3, #3
 *   movs r2, #0
 *   movs r1, #7
 *   mov.w r0, #0x10c
 *   b.w ext_081d1588
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d18e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 <= 1u) {
        r3 = 1;
    } else {
        r3 = 3;
    }
    return ext_081d1588(0x10c, 7, 0, r3);
}
