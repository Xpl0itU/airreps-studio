/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cmp_ite_mov_mov__08265bb4 — S865 CM4 image, flash 0x08265BB4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08265bb4__08265bb4.c.
 *
 * Original disassembly:
 *   cmp r0, #0
 *   ite eq
 *   moveq r0, #6
 *   movne r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmp_ite_mov_mov__08265bb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if (a0 == 0) {
        r0 = 6;
    } else {
        r0 = 0;
    }
    return r0;
}
