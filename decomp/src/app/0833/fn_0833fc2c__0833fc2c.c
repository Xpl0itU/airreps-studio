/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833fc2c — S705 CM4 image, flash 0x0833FC2C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833fc2c__0833fc2c.c.
 *
 * Original disassembly:
 *   adds r1, #1
 *   adds r0, #1
 *   uxtb r1, r1
 *   uxtb r0, r0
 *   b.w ext_0833fc04
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833fc04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833fc2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0833fc04((a0 + 1) & 0xff, (a1 + 1) & 0xff, a2, a3);
}
