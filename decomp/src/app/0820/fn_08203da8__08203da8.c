/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08203da8 — S705 CM4 image, flash 0x08203DA8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08203da8__08203da8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081fdb6e
 *   sub.w r3, r0, #0x60
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb6e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08203da8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fdb6e(a0, a1, a2, a3);
    uint32_t r3 = r0 - 0x60;
    return (r3 == 0) ? 1 : 0;
}
