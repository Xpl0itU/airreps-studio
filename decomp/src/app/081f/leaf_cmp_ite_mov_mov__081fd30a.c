/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_cmp_ite_mov_mov__081fd30a — S865 CM4 image, flash 0x081FD30A, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_081fd30a__081fd30a.c.
 *
 * Original disassembly:
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #0x1a
 *   moveq r0, #0x17
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_ite_mov_mov__081fd30a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        a0 = 0x1a;
    } else {
        a0 = 0x17;
    }
    return a0;
}
