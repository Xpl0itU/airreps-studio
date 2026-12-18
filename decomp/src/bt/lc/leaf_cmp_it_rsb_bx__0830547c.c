/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * leaf_cmp_it_rsb_bx__0830547c — S865 CM4 image, flash 0x0830547C, 8 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0830547c__0830547c.c.
 *
 * Original disassembly:
 *   cmp r0, #0
 *   it lt
 *   rsblt r0, r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_it_rsb_bx__0830547c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((int32_t)a0 < 0) {
        a0 = 0u - a0;
    }
    return a0;
}
