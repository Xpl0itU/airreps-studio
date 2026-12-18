/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cbnz_mov_bx_cmp__081e4800 — S865 CM4 image, flash 0x081E4800, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081e4800__081e4800.c.
 *
 * Original disassembly:
 *   cbnz r0, .L81e4806_081e4800
 *   mov r0, r1
 *   bx lr
 *   .L81e4806_081e4800:
 *   cmp r0, #1
 *   bne .L81e480e_081e4800
 *   adds r0, r1, #4
 *   bx lr
 *   .L81e480e_081e4800:
 *   cmp r0, #2
 *   ite eq
 *   addeq.w r0, r1, #9
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbnz_mov_bx_cmp__081e4800(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if (r0 == 0) {
        r0 = a1;
        return r0;
    }

L81e4806_081e4800:
    if (r0 != 1) {
        goto L81e480e_081e4800;
    }
    return a1 + 4;

L81e480e_081e4800:
    if (r0 == 2) {
        r0 = a1 + 9;
    } else {
        r0 = 0;
    }
    return r0;
}
