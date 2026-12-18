/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldr_ldrd_cmp_itee__081da740 — S865 CM4 image, flash 0x081DA740, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081da740__081da740.c.
 *
 * Original disassembly:
 *   ldr r2, [r0, #8]
 *   ldrd.w r3, r0, [r0]
 *   cmp r3, r0
 *   itee hs
 *   subhs r0, r3, r0
 *   rsblo.w r0, r0, r2, lsl #1
 *   addlo r0, r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_ldrd_cmp_itee__081da740(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);

    if (r3 >= r0) {
        r0 = r3 - r0;
    } else {
        r0 = (r2 << 1) - r0; /* rsblo.w r0, r0, r2, lsl #1 */
        r0 = r0 + r3;
    }
    return r0;
}
