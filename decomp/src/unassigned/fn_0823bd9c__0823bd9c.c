/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0823bd9c — S705 CM4 image, flash 0x0823BD9C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823bd9c__0823bd9c.c.
 *
 * Original disassembly:
 *   cbz r0, .L823bda4_0823bd9c
 *   movs r1, #0x6c
 *   b.w ext_0823bd80
 *   .L823bda4_0823bd9c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bd80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823bd9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    if (r0 == 0) {
        goto L823bda4_0823bd9c;
    }
    r1 = 0x6c;
    return ext_0823bd80(r0, r1, a2, a3);
L823bda4_0823bd9c:
    return r0;
}
