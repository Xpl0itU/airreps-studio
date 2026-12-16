/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0820c954 — S705 CM4 image, flash 0x0820C954, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820c954__0820c954.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   mov r1, r2
 *   b.w ext_0820c838
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1, r2, r3 = a3;
    r2 = 0;
    r1 = r2;
    return ext_0820c838(r0, r1, r2, r3);
}
