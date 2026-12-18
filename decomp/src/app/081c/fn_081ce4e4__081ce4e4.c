/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ce4e4 — S705 CM4 image, flash 0x081CE4E4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ce4e4__081ce4e4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r2, [r3, #0x14]
 *   bfi.w r2, r0, #0x10, #1
 *   str r2, [r3, #0x14]
 *   bx lr
 *   .word 0xa2060000  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ce4e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r3 = 0xa2060000u;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x14);
    r2 = (r2 & ~(1u << 16)) | ((a0 & 1u) << 16);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = r2;
    return a0;
}
