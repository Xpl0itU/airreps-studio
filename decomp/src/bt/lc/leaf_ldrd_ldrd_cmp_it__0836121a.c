/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldrd_ldrd_cmp_it__0836121a — S865 CM4 image, flash 0x0836121A, 22 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0836121a__0836121a.c.
 *
 * Original disassembly:
 *   ldrd.w r2, r3, [r0]
 *   ldrd.w r0, r1, [r1]
 *   cmp r1, r3
 *   it eq
 *   cmpeq r0, r2
 *   ite lo
 *   movlo r0, #1
 *   movhs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrd_ldrd_cmp_it__0836121a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t lo;

    if (r1 == r3) {
        lo = (r0 < r2); /* cmpeq r0, r2 */
    } else {
        lo = (r1 < r3); /* cmp r1, r3 */
    }
    if (lo) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
