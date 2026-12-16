/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08267c4c — S705 CM4 image, flash 0x08267C4C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08267c4c__08267c4c.c.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   ldrh r3, [r1]
 *   cbz r0, .L8267c5a_08267c4c
 *   ldrh r0, [r0, #0xc]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L8267c5a_08267c4c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08267c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    if (r0 != 0) {
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
        r3 = r0 - r3;
        r0 = 0u - r3;
        uint32_t c = (r3 == 0) ? 1u : 0u;
        r0 = r0 + r3 + c;
    }
    return r0;
}
