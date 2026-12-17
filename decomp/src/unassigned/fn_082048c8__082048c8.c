/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082048c8 — S605 CM4 image, flash 0x082048C8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082048c8__082048c8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081fe68e
 *   sub.w r3, r0, #0x60
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe68e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082048c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    uint32_t r0n;

    r0 = ext_081fe68e(r0, r1, r2, a3);
    r3 = r0 - 0x60;
    r0n = 0u - r3;
    r0 = r0n + r3 + ((r3 == 0u) ? 1u : 0u);
    return r0;
}
