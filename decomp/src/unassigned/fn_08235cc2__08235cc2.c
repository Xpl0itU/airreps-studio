/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08235cc2 — S705 CM4 image, flash 0x08235CC2, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08235cc2__08235cc2.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0x10]
 *   add r1, r3
 *   ldr r3, [r0, #8]
 *   str r1, [r0, #0x10]
 *   cmp r1, r3
 *   itt eq
 *   moveq r3, #0
 *   streq r3, [r0, #0x10]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235cc2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    uint32_t r1 = a1 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r1;
    if (r1 == r3) {
        r3 = 0;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r3;
    }
    return a0;
}
