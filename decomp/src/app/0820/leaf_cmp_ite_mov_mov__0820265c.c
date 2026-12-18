/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cmp_ite_mov_mov__0820265c — S865 CM4 image, flash 0x0820265C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0820265c__0820265c.c.
 *
 * Original disassembly:
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #0x20
 *   moveq r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_ite_mov_mov__0820265c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if (a0 != 0) {
        r0 = 0x20;
    } else {
        r0 = 0;
    }
    return r0;
}
