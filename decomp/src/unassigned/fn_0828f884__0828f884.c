/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828f884 — S605 CM4 image, flash 0x0828F884, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828f884__0828f884.c.
 *
 * Original disassembly:
 *   cbnz r1, .L828f88c_0828f884
 *   movs r1, #0x17
 *   .L828f888_0828f884:
 *   b.w ext_08278818
 *   .L828f88c_0828f884:
 *   movs r1, #0x1b
 *   b .L828f888_0828f884
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08278818(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828f884(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    if (a1 != 0) {
        r1 = 0x1b;
    } else {
        r1 = 0x17;
    }
    return ext_08278818(a0, r1, a2, a3);
}
