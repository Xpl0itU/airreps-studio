/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_mvn_sdiv_bx__082ec3ac — S865 CM4 image, flash 0x082EC3AC, 10 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082ec3ac__082ec3ac.c.
 *
 * Original disassembly:
 *   mvn.w r3, #0x80000000
 *   sdiv.w r0, r3, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_mvn_sdiv_bx__082ec3ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = ~0x80000000u;

    return (uint32_t)((int32_t)r3 / (int32_t)a0);
}
