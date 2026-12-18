/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_ldr_cbz_ldr_bics__0827898c — S865 CM4 image, flash 0x0827898C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0827898c__0827898c.c.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   cbz r0, .L827899c_0827898c
 *   ldr r3, [r0, #4]
 *   bics.w r3, r1, r3
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   .L827899c_0827898c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_cbz_ldr_bics__0827898c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;

    if (r0 == 0) {
        goto L827899c_0827898c;
    }
    {
        uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
        uint32_t t = a1 & ~r3;

        if (t == 0) {
            r0 = 1;
        } else {
            r0 = 0;
        }
    }
L827899c_0827898c:
    return r0;
}
