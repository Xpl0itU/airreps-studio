/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_cmp_itte_add_uxtb__0828bd68 — S865 CM4 image, flash 0x0828BD68, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0828bd68__0828bd68.c.
 *
 * Original disassembly:
 *   cmp r0, #9
 *   itte ls
 *   addls r0, #0x30
 *   uxtbls r0, r0
 *   movhi r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_itte_add_uxtb__0828bd68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 9) {
        a0 = a0 + 0x30;
        a0 = a0 & 0xff;
    } else {
        a0 = 0;
    }
    return a0;
}
