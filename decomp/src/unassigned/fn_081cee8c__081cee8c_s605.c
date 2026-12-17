/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 75 seeded input cases (53 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081cee8c — S605 CM4 image, flash 0x081CEE8C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cee8c__081cee8c.c.
 *
 * Original disassembly:
 *   adds r3, r0, #4
 *   movs r0, #0
 *   .L81cee90_081cee8c:
 *   ldr.w r2, [r3, #-0x4]
 *   adds r3, #8
 *   cbnz r2, .L81cee9a_081cee8c
 *   bx lr
 *   .L81cee9a_081cee8c:
 *   ldr.w r1, [r3, #-0x8]
 *   mla.w r0, r1, r2, r0
 *   b .L81cee90_081cee8c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cee8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 4u;
    uint32_t r0 = 0u;
L81cee90_081cee8c:
    {
        uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 - 4);
        r3 = r3 + 8u;
        if (r2 == 0u) {
            return r0;
        }
        {
            uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 - 8);
            r0 = r1 * r2 + r0;
        }
    }
    goto L81cee90_081cee8c;
}
