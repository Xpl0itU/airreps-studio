/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083606f8 — S605 CM4 image, flash 0x083606F8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083606f8__083606f8.c.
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

uint32_t fn_083606f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1 >> 3;
    uint32_t r3 = 1u;
    uint32_t r1 = a1 & 7u;
    r3 = r3 << r1;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2);
    r1 = r1 & ~r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = (uint8_t)r1;
    return a0;
}
