/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cc1e6 — S705 CM4 image, flash 0x081CC1E6, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cc1e6__081cc1e6.c.
 *
 * Original disassembly:
 *   orr.w r3, r3, #0x100
 *   orr.w r1, r2, r1, lsl #8
 *   str r1, [r0, #0x24]
 *   str r3, [r0, #0x48]
 *   movs r3, #3
 *   strb r3, [r0, #0x18]
 *   ldrb r3, [r0, #0xe]
 *   orr.w r3, r3, #1
 *   strb r3, [r0, #0xe]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc1e6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    uint32_t r3 = a3;
    r3 = r3 | 0x100;
    r1 = a2 | (r1 << 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x24) = r1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x48) = r3;
    r3 = 3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = (uint8_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe);
    r3 = r3 | 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)r3;
    return a0;
}
