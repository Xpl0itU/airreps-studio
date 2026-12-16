/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0820c1c6 — S705 CM4 image, flash 0x0820C1C6, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820c1c6__0820c1c6.c.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   mov r3, r0
 *   cbz r0, .L820c1d6_0820c1c6
 *   cbz r1, .L820c1d6_0820c1c6
 *   cbz r2, .L820c1d6_0820c1c6
 *   pop {r4, r5}
 *   b.w ext_08301508
 *   .L820c1d6_0820c1c6:
 *   mov r0, r3
 *   pop {r4, r5}
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c1c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    if (a0 != 0 && a1 != 0 && a2 != 0)
        return ext_08301508(a0, a1, a2, r3);
    return r3;
}
