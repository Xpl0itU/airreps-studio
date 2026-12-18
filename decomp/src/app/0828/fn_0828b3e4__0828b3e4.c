/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828b3e4 — S705 CM4 image, flash 0x0828B3E4, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828b3e4__0828b3e4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   strh r0, [r3, #8]
 *   bx lr
 *   .word 0x14241420  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828b3e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x14241420;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint16_t)r0;
    return r0;
}
