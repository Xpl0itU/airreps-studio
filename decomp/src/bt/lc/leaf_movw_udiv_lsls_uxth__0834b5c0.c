/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_movw_udiv_lsls_uxth__0834b5c0 — S865 CM4 image, flash 0x0834B5C0, 30 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0834b5c0__0834b5c0.c.
 *
 * Original disassembly:
 *   movw.w r3, #0x9c4
 *   udiv.w r3, r0, r3
 *   lsls r3, r3, #1
 *   uxth r3, r3
 *   cmp r3, #1
 *   itte hi
 *   subhi r3, #2
 *   uxthhi r0, r3
 *   movls r0, #0
 *   cmp r0, r1
 *   it hs
 *   movhs r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_movw_udiv_lsls_uxth__0834b5c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x9c4;
    uint32_t r0;

    r3 = a0 / r3;
    r3 = r3 << 1;
    r3 = r3 & 0xffff;
    if (r3 > 1) {
        r3 = r3 - 2;
        r0 = r3 & 0xffff;
    } else {
        r0 = 0;
    }
    if (r0 >= a1) {
        r0 = a1;
    }
    return r0;
}
