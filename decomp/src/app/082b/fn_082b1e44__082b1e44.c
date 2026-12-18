/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082b1e44 — S605 CM4 image, flash 0x082B1E44, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b1e44__082b1e44.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movw.w r1, #0xffff
 *   b ext_082b1e3c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b1e3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b1e44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r1 = 0xffff;
    return ext_082b1e3c(a0, r1, a2, r3);
}
