/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082cf264 — S705 CM4 image, flash 0x082CF264, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cf264__082cf264.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   bl ext_082cf214
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf214(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf264(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 1;
    uint32_t r0 = ext_082cf214(a0, a1, r2, a3);
    return (r0 != 0) ? 1u : 0u;
}
