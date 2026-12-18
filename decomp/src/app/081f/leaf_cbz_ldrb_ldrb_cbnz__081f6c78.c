/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cbz_ldrb_ldrb_cbnz__081f6c78 — S865 CM4 image, flash 0x081F6C78, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081f6c78__081f6c78.c.
 *
 * Original disassembly:
 *   cbz r0, .L81f6c94_081f6c78
 *   ldrb r3, [r0, #3]
 *   ldrb r0, [r0, #2]
 *   cbnz r3, .L81f6c8a_081f6c78
 *   ands.w r0, r0, #3
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .L81f6c8a_081f6c78:
 *   and.w r0, r0, #3
 *   subs r3, r0, #3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L81f6c94_081f6c78:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_ldrb_ldrb_cbnz__081f6c78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    uint32_t c;

    if (r0 == 0) {
        goto L81f6c94_081f6c78;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 3);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 2);
    if (r3 != 0) {
        goto L81f6c8a_081f6c78;
    }
    r0 = r0 & 3u;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;

L81f6c8a_081f6c78:
    r0 = r0 & 3u;
    r3 = r0 - 3;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;

L81f6c94_081f6c78:
    return r0;
}
