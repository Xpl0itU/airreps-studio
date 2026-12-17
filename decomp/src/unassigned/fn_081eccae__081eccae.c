/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081eccae — S605 CM4 image, flash 0x081ECCAE, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081eccae__081eccae.c.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   bls .L81eccc4_081eccae
 *   subs r3, r0, #4
 *   cmp r3, #1
 *   bls .L81eccc8_081eccae
 *   subs r0, #0xa
 *   cmp r0, #5
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #6
 *   bx lr
 *   .L81eccc4_081eccae:
 *   movs r0, #1
 *   bx lr
 *   .L81eccc8_081eccae:
 *   movs r0, #5
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081eccae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 <= 3) {
        return 1;
    }
    r3 = a0 - 4;
    if (r3 <= 1) {
        return 5;
    }
    r3 = a0 - 0xa;
    if (r3 > 5) {
        return 0;
    }
    return 6;
}
