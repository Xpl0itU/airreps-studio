/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082ccd88 — S705 CM4 image, flash 0x082CCD88, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ccd88__082ccd88.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   mov.w r2, #0x248
 *   mla.w r0, r2, r0, r3
 *   bx lr
 *   .word 0x14242b20  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ccd88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r2, r3;
    r3 = 0x14242b20;
    r2 = 0x248;
    r0 = r2 * a0 + r3;
    return r0;
}
