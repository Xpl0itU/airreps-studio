/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356664 — S705 CM4 image, flash 0x08356664, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356664__08356664.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr.w r0, [r3, #0x10c]
 *   bic.w r0, r0, #0xf0000000
 *   bic.w r0, r0, #3
 *   adds r0, #4
 *   bx lr
 *   .word 0xb0010000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356664(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 0xb0010000;
    a0 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x10c);
    a0 = a0 & ~(uint32_t)0xf0000000;
    a0 = a0 & ~(uint32_t)3;
    a0 = a0 + 4;
    return a0;
}
