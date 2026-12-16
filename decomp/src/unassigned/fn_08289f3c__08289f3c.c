/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08289f3c — S705 CM4 image, flash 0x08289F3C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08289f3c__08289f3c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   adds r0, #0x60
 *   bl ext_08276384
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08276384(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08289f3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08276384(a0 + 0x60, a1, a2, a3);
}
