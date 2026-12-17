/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828f890 — S605 CM4 image, flash 0x0828F890, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828f890__0828f890.c.
 *
 * Original disassembly:
 *   cbnz r2, .L828f898_0828f890
 *   movs r2, #0x17
 *   .L828f894_0828f890:
 *   b.w ext_08278b5c
 *   .L828f898_0828f890:
 *   movs r2, #0x1b
 *   b .L828f894_0828f890
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08278b5c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828f890(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    if (a2 != 0) {
        r2 = 0x1b;
    } else {
        r2 = 0x17;
    }
    return ext_08278b5c(a0, a1, r2, a3);
}
