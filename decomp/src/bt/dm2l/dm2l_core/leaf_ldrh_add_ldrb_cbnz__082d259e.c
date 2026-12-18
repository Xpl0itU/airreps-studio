/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_ldrh_add_ldrb_cbnz__082d259e — S865 CM4 image, flash 0x082D259E, 24 bytes.
 * Module: bt/dm2l/dm2l_core [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082d259e__082d259e.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   add r0, r3
 *   ldrb.w r3, [r0, #-0x8]
 *   cbnz r3, .L82d25b2_082d259e
 *   ldrh r3, [r0]
 *   subs r3, r3, r1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L82d25b2_082d259e:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldrh_add_ldrb_cbnz__082d259e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r0 = a0 + r3;
    uint32_t c;

    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 - 8);
    if (r3 != 0) {
        goto L82d25b2_082d259e;
    }
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0);
    r3 = r3 - a1;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;
    return r0;

L82d25b2_082d259e:
    return 0;
}
