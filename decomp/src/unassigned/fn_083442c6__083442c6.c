/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083442c6 — S605 CM4 image, flash 0x083442C6, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083442c6__083442c6.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08343de0
 *   cbz r0, .L83442d6_083442c6
 *   pop.w {r3, lr}
 *   b.w ext_08344148
 *   .L83442d6_083442c6:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08343de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08344148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083442c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08343de0(a0, a1, a2, a3);
    if (r0 == 0) {
        return 0;
    }
    return ext_08344148(r0, a1, a2, a3);
}
