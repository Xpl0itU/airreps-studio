/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082b0e54 — S605 CM4 image, flash 0x082B0E54, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b0e54__082b0e54.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #4]
 *   b.w ext_082cfd1a
 *   .word 0x142426f0  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cfd1a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b0e54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x142426f0u;
    return ext_082cfd1a(r0, a1, a2, a3);
}
