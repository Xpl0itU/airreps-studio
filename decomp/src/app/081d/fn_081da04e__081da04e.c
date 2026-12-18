/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081da04e — S705 CM4 image, flash 0x081DA04E, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081da04e__081da04e.c.
 *
 * Original disassembly:
 *   movs r0, #0xd
 *   b ext_081d9dde
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9dde(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081da04e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d9dde(0xd, a1, a2, a3);
}
