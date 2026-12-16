/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0823af86 — S705 CM4 image, flash 0x0823AF86, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823af86__0823af86.c.
 *
 * Original disassembly:
 *   cbz r0, .L823af8e_0823af86
 *   movs r1, #0x84
 *   b.w ext_0823bd80
 *   .L823af8e_0823af86:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bd80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823af86(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    if (r0 == 0) {
        goto L823af8e_0823af86;
    }
    r1 = 0x84;
    return ext_0823bd80(r0, r1, a2, a3);
L823af8e_0823af86:
    return r0;
}
