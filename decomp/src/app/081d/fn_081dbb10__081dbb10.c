/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081dbb10 — S705 CM4 image, flash 0x081DBB10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081dbb10__081dbb10.c.
 *
 * Original disassembly:
 *   rsb.w r0, r0, #0x10
 *   lsls r1, r0
 *   sxth r1, r1
 *   asr.w r0, r1, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbb10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x10u - a0;
    uint32_t r1 = a1 << (r0 & 0xffu);
    r1 = (uint32_t)(int32_t)(int16_t)r1;
    r0 = (uint32_t)((int32_t)r1 >> (r0 & 0xffu));
    return r0;
}
