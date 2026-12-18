/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08287ec8 — S705 CM4 image, flash 0x08287EC8, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08287ec8__08287ec8.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   b.w ext_08281b78
 *   .word 0x0828626d  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281b78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08287ec8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0828626dU;
    return ext_08281b78(a0, r1, a2, a3);
}
