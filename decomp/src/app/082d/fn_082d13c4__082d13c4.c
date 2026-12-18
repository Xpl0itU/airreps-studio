/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082d13c4 — S605 CM4 image, flash 0x082D13C4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d13c4__082d13c4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   bl ext_082d1374
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d1374(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d13c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 1;
    uint32_t r0 = ext_082d1374(a0, a1, r2, a3);
    r0 = r0 - 0;
    if (r0 != 0) r0 = 1;
    return r0;
}
