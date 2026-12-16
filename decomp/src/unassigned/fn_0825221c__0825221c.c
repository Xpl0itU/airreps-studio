/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0825221c — S705 CM4 image, flash 0x0825221C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825221c__0825221c.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   mov r2, r3
 *   b.w ext_08252188
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08252188(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825221c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = r3;
    return ext_08252188(a0, a1, r2, r3);
}
