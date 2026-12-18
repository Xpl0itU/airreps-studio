/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d3e80 — S705 CM4 image, flash 0x082D3E80, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d3e80__082d3e80.c.
 *
 * Original disassembly:
 *   subs r2, r0, r1
 *   uxth r3, r2
 *   lsls r2, r2, #0x10
 *   itt mi
 *   submi r0, r1, r0
 *   uxthmi r3, r0
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d3e80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 - a1;
    uint32_t r3 = (uint16_t)r2;
    r2 = r2 << 0x10;
    if ((int32_t)r2 < 0) {
        a0 = a1 - a0;
        r3 = (uint16_t)a0;
    }
    return r3;
}
