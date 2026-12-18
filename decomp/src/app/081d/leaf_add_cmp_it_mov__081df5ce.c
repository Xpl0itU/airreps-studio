/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * leaf_add_cmp_it_mov__081df5ce — S865 CM4 image, flash 0x081DF5CE, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_081df5ce__081df5ce.c.
 *
 * Original disassembly:
 *   add.w r3, r0, #-0x80000000
 *   cmp.w r3, #0x20000000
 *   it lo
 *   movlo r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_add_cmp_it_mov__081df5ce(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 0x80000000u;

    if (r3 < 0x20000000u) {
        a0 = r3;
    }
    return a0;
}
