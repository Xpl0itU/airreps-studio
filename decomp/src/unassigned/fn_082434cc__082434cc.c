/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082434cc — S605 CM4 image, flash 0x082434CC, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082434cc__082434cc.c.
 *
 * Original disassembly:
 *   cbnz r0, .L82434d2_082434cc
 *   b.w ext_082431bc
 *   .L82434d2_082434cc:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082431bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082434cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return 1;
    }
    return ext_082431bc(a0, a1, a2, a3);
}
