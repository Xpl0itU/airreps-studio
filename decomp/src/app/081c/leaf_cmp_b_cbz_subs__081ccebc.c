/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cmp_b_cbz_subs__081ccebc — S865 CM4 image, flash 0x081CCEBC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081ccebc__081ccebc.c.
 *
 * Original disassembly:
 *   cmp r0, #8
 *   bhi .L81cceca_081ccebc
 *   cbz r0, .L81ccece_081ccebc
 *   subs r3, r0, #7
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L81cceca_081ccebc:
 *   movs r0, #0
 *   bx lr
 *   .L81ccece_081ccebc:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_b_cbz_subs__081ccebc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r0;
    uint32_t c;

    if (a0 > 8) {
        goto L81cceca_081ccebc;
    }
    if (a0 == 0) {
        goto L81ccece_081ccebc;
    }
    r3 = a0 - 7;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;
    return r0;

L81cceca_081ccebc:
    return 0;

L81ccece_081ccebc:
    return 1;
}
