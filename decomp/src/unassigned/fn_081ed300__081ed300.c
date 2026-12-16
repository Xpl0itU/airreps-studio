/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ed300 — S705 CM4 image, flash 0x081ED300, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ed300__081ed300.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   movs r0, #0xf
 *   b.w ext_081ebdf4
 *   .word 0x081ed345  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ebdf4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed300(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x081ed345u;
    return ext_081ebdf4(0xf, r1, a2, a3);
}
