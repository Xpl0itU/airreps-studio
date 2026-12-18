/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_add_bx__081e479c — S865 CM4 image, flash 0x081E479C, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081e479c__081e479c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3}
 *   add sp, #0x10
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_add_bx__081e479c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return a0;
}
