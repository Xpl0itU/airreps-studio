/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828da14 — S705 CM4 image, flash 0x0828DA14, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828da14__0828da14.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldr r0, [r3]
 *   bx lr
 *   .word 0x14208b30  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828da14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14208b30;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return *(uint32_t *)((uint8_t *)(uintptr_t)r3);
}
