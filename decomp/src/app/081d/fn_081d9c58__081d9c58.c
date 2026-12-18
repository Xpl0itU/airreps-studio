/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d9c58 — S705 CM4 image, flash 0x081D9C58, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d9c58__081d9c58.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3, #0x2c]
 *   adds r0, #3
 *   bic.w r0, r0, #3
 *   bx lr
 *   .word 0x0424a28c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d9c58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r3;
    r3 = 0x0424a28c;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x2c);
    r0 = r0 + 3;
    r0 = r0 & ~(uint32_t)3;
    return r0;
}
