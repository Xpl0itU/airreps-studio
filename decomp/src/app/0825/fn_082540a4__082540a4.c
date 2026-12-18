/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082540a4 — S705 CM4 image, flash 0x082540A4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082540a4__082540a4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081fe0e0
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe0e0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082540a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = ext_081fe0e0(r0, r1, r2, r3);
    r0 = r0 - 0;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
