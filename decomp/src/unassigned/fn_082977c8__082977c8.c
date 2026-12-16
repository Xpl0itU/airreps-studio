/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082977c8 — S705 CM4 image, flash 0x082977C8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082977c8__082977c8.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [r2]
 *   bic.w r3, r3, #0x7f
 *   orr.w r3, r3, #0x32
 *   str r3, [r2]
 *   bx lr
 *   .word 0xb100004c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082977c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0xb100004cu;
    r3 = (r3 & ~0x7fu) | 0x32u;
    *(uint32_t *)(uintptr_t)0xb100004cu = r3;
    return a0;
}
