/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_ldrd_ldrd_cmp__08361230 — S865 CM4 image, flash 0x08361230, 22 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08361230__08361230.c.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   ldrd.w r2, r3, [r1]
 *   ldrd.w r4, r5, [r0]
 *   cmp r5, r3
 *   itte eq
 *   cmpeq r4, r2
 *   moveq r0, #1
 *   movne r0, #0
 *   pop {r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_ldrd_ldrd_cmp__08361230(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0;

    if (r5 == r3) {
        if (r4 == r2) {
            r0 = 1;
        } else {
            r0 = 0;
        }
    } else {
        r0 = 0;
    }
    return r0;
}
