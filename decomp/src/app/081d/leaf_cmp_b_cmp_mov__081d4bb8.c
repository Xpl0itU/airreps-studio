/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_cmp_b_cmp_mov__081d4bb8 — S865 CM4 image, flash 0x081D4BB8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_081d4bb8__081d4bb8.c.
 *
 * Original disassembly:
 *   cmp r0, r1
 *   blt .L81d4bc4_081d4bb8
 *   cmp r0, r2
 *   mov r1, r0
 *   it ge
 *   movge r1, r2
 *   .L81d4bc4_081d4bb8:
 *   mov r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_b_cmp_mov__081d4bb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;

    if ((int32_t)r0 < (int32_t)r1) {
        goto L81d4bc4_081d4bb8;
    }
    r1 = r0;
    if ((int32_t)r0 >= (int32_t)a2) {
        r1 = a2;
    }
L81d4bc4_081d4bb8:
    r0 = r1;
    return r0;
}
