/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * leaf_cmp_it_add_bx__081df5c0 — S865 CM4 image, flash 0x081DF5C0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_081df5c0__081df5c0.c.
 *
 * Original disassembly:
 *   cmp.w r0, #0x10000000
 *   it lo
 *   addlo.w r0, r0, #-0x80000000
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_it_add_bx__081df5c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 < 0x10000000u) {
        a0 = a0 + 0x80000000u;
    }
    return a0;
}
