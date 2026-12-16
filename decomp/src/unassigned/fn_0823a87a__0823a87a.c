/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0823a87a — S705 CM4 image, flash 0x0823A87A, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823a87a__0823a87a.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   cbz r0, .L823a886_0823a87a
 *   movs r2, #2
 *   movs r0, #1
 *   b.w ext_0823a660
 *   .L823a886_0823a87a:
 *   movs r0, #0x14
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823a660(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823a87a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    if (a0 == 0u)
        return 0x14u;
    uint32_t r2 = 2u;
    uint32_t r0 = 1u;
    return ext_0823a660(r0, r1, r2, a3);
}
