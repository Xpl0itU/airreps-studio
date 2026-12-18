/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d1848 — S705 CM4 image, flash 0x082D1848, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d1848__082d1848.c.
 *
 * Original disassembly:
 *   eors r1, r0
 *   and.w r1, r1, #0x1f
 *   movs r0, #0
 *   .L82d1850_082d1848:
 *   cbnz r1, .L82d1854_082d1848
 *   bx lr
 *   .L82d1854_082d1848:
 *   and.w r3, r1, #1
 *   add r0, r3
 *   uxtb r0, r0
 *   lsrs r1, r1, #1
 *   b .L82d1850_082d1848
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d1848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = (a1 ^ a0) & 0x1f;
    uint32_t r0 = 0;
    uint32_t r3;
L82d1850_082d1848:
    if (r1 == 0) {
        return r0;
    }
    r3 = r1 & 1;
    r0 = r0 + r3;
    r0 = (uint8_t)r0;
    r1 = r1 >> 1;
    goto L82d1850_082d1848;
}
