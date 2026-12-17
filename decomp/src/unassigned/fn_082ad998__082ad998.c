/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ad998 — S605 CM4 image, flash 0x082AD998, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ad998__082ad998.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x10]
 *   movs r2, #1
 *   ldr r3, [r1, #4]
 *   lsl.w r0, r2, r0
 *   bic.w r3, r3, r0
 *   str r3, [r1, #4]
 *   bx lr
 *   .word 0x14241f00  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ad998(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x14241f00u;
    uint32_t r2 = 1;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 4);
    uint32_t r0 = r2 << a0;
    r3 = r3 & ~r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 4) = r3;
    return r0;
}
