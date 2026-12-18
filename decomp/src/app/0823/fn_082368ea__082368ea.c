/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082368ea — S605 CM4 image, flash 0x082368EA, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082368ea__082368ea.c.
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

uint32_t fn_082368ea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r1 = a1;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    r1 = r1 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r1;
    if (r1 == r3) {
        r3 = 0;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r3;
    }
    return a0;
}
