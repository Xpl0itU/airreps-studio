/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08286f62 — S705 CM4 image, flash 0x08286F62, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08286f62__08286f62.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0x44
 *   subs r0, #0x2c
 *   b.w ext_08288c00
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08288c00(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08286f62(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08288c00(a0 - 0x2c, 0x44, 0, a3);
}
