/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_and_ands_itt_rsb__083653dc — S865 CM4 image, flash 0x083653DC, 18 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_083653dc__083653dc.c.
 *
 * Original disassembly:
 *   and.w r3, r0, #3
 *   ands.w r0, r0, #3
 *   itt ne
 *   rsbne.w r0, r3, #4
 *   uxtbne r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_and_ands_itt_rsb__083653dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 & 3u;
    uint32_t r0 = a0 & 3u;

    if (r0 != 0) {
        r0 = 4 - r3; /* rsbne.w r0, r3, #4 */
        r0 = r0 & 0xffu; /* uxtbne r0, r0 */
    }
    return r0;
}
