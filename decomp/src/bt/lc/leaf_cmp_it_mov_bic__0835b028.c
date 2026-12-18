/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cmp_it_mov_bic__0835b028 — S865 CM4 image, flash 0x0835B028, 14 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0835b028__0835b028.c.
 *
 * Original disassembly:
 *   cmp r0, r1
 *   it ge
 *   movge r0, r1
 *   bic.w r0, r0, r0, asr #31
 *   uxtb r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_it_mov_bic__0835b028(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if ((int32_t)r0 >= (int32_t)a1) {
        r0 = a1;
    }
    r0 = r0 & ~(uint32_t)((int32_t)r0 >> 31); /* bic.w r0, r0, r0, asr #31 */
    r0 = r0 & 0xffu; /* uxtb r0, r0 */
    return r0;
}
