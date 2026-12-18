/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082092f8 — S705 CM4 image, flash 0x082092F8, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082092f8__082092f8.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   movs r0, #0x1e
 *   b.w ext_081fa44c
 *   .word 0x14207284  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa44c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082092f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081fa44c(0x1e, 0x14207284, a2, a3);
}
