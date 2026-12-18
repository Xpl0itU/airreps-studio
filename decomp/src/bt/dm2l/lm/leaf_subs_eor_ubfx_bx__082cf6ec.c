/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_subs_eor_ubfx_bx__082cf6ec — S865 CM4 image, flash 0x082CF6EC, 12 bytes.
 * Module: bt/dm2l/lm [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082cf6ec__082cf6ec.c.
 *
 * Original disassembly:
 *   subs r0, r1, r0
 *   eor.w r0, r0, #0x8000000
 *   ubfx.w r0, r0, #0x1b, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_eor_ubfx_bx__082cf6ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a1 - a0;

    r0 = r0 ^ 0x08000000u;
    r0 = (r0 >> 0x1b) & 1u; /* ubfx.w r0, r0, #0x1b, #1 */
    return r0;
}
