/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f4774 — S705 CM4 image, flash 0x081F4774, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f4774__081f4774.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L81f477e_081f4774
 *   ldrh r0, [r3, #6]
 *   bx lr
 *   .L81f477e_081f4774:
 *   movw.w r0, #0xffff
 *   bx lr
 *   .word 0x14231640  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f4774(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14231640;
    if (r3 != 0) {
        return *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 6);
    }
    return 0xffff;
}
