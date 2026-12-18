/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldrb_ldrb_lsrs_and__0834faee — S865 CM4 image, flash 0x0834FAEE, 18 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0834faee__0834faee.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #2]
 *   ldrb r2, [r0, #1]
 *   lsrs r3, r3, #2
 *   and.w r2, r2, #7
 *   adds r3, #4
 *   add.w r0, r3, r2, lsl #6
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrb_ldrb_lsrs_and__0834faee(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);

    r3 = r3 >> 2;
    r2 = r2 & 7u;
    r3 = r3 + 4;
    return r3 + (r2 << 6);
}
