/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e2f1c — S705 CM4 image, flash 0x081E2F1C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e2f1c__081e2f1c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   movs r2, #0x38
 *   mla.w r0, r2, r0, r3
 *   movs r3, #0
 *   str r3, [r0, #0x14]
 *   str r3, [r0, #0x18]
 *   bx lr
 *   .word 0x14206db0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e2f1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206db0;
    uint32_t r2 = 0x38;
    a0 = r2 * a0 + r3;
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = r3;
    return a0;
}
