/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_ldr_subs_rsbs_adcs__08281ee8 — S865 CM4 image, flash 0x08281EE8, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_08281ee8__08281ee8.c.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   subs r3, r1, r0
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_subs_rsbs_adcs__08281ee8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r3 = a1 - r0;
    uint32_t carry = (r3 == 0) ? 1u : 0u;   /* rsbs: C set when no borrow, i.e. r3 == 0 */

    r0 = 0u - r3;
    r0 = r0 + r3 + carry;
    return r0;
}
