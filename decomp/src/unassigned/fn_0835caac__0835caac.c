/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835caac — S705 CM4 image, flash 0x0835CAAC, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835caac__0835caac.c.
 *
 * Original disassembly:
 *   lsrs r2, r1, #3
 *   movs r3, #1
 *   and.w r1, r1, #7
 *   lsls r3, r1
 *   ldrb r1, [r0, r2]
 *   bic.w r1, r1, r3
 *   strb r1, [r0, r2]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835caac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1 >> 3;
    uint32_t r3 = 1;
    uint32_t r1 = a1 & 7;
    r3 <<= r1;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2);
    r1 &= ~r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = r1;
    return a0;
}
