/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082c72b6 — S605 CM4 image, flash 0x082C72B6, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082c72b6__082c72b6.c.
 *
 * Original disassembly:
 *   mov r1, r5
 *   movs r0, #4
 *   b ext_082c729a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c729a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c72b6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5;
    uint32_t r1 = r5;
    return ext_082c729a(4, r1, a2, a3);
}
