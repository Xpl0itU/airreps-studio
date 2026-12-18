/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cbz_subs_str_movs__083431a0 — S865 CM4 image, flash 0x083431A0, 16 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_083431a0__083431a0.c.
 *
 * Original disassembly:
 *   cbz r2, .L83431aa_083431a0
 *   subs r0, r1, r0
 *   str r0, [r2]
 *   movs r0, #0
 *   bx lr
 *   .L83431aa_083431a0:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_subs_str_movs__083431a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 0) {
        goto L83431aa_083431a0;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = a1 - a0;
    return 0;

L83431aa_083431a0:
    return 0xffffffffu;
}
