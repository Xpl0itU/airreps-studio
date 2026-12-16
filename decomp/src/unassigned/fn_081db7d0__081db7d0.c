/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081db7d0 — S705 CM4 image, flash 0x081DB7D0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081db7d0__081db7d0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081db7bc
 *   rsb.w r0, r0, #0x40
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081db7bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081db7d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081db7bc(a0, a1, a2, a3);
    return 0x40 - r0;
}
