/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823d94c — S705 CM4 image, flash 0x0823D94C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823d94c__0823d94c.c.
 *
 * Original disassembly:
 *   cbz r0, .L823d958_0823d94c
 *   cmp r0, #1
 *   ite ne
 *   movne r0, #0xff
 *   moveq r0, #4
 *   bx lr
 *   .L823d958_0823d94c:
 *   movs r0, #3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823d94c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 == 0) {
        goto L823d958_0823d94c;
    }
    if (r0 != 1) {
        r0 = 0xff;
    } else {
        r0 = 4;
    }
    return r0;
L823d958_0823d94c:
    r0 = 3;
    return r0;
}
