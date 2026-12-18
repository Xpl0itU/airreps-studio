/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08347c26 — S705 CM4 image, flash 0x08347C26, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08347c26__08347c26.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #2]
 *   ldrb r2, [r0, #1]
 *   lsrs r3, r3, #2
 *   and.w r2, r2, #7
 *   adds r3, #4
 *   add.w r0, r3, r2, lsl #6
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08347c26(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    r3 >>= 2;
    r2 &= 7;
    r3 += 4;
    return r3 + (r2 << 6);
}
