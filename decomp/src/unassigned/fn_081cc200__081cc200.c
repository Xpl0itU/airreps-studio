/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cc200 — S705 CM4 image, flash 0x081CC200, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cc200__081cc200.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   str r3, [r0, #0x24]
 *   str r3, [r0, #0x48]
 *   strb r3, [r0, #0x18]
 *   strb r3, [r0, #0x19]
 *   strb.w r3, [r0, #0x20]
 *   ldrb r2, [r0, #0xe]
 *   and.w r2, r2, #2
 *   strb r2, [r0, #0xe]
 *   strb r3, [r0, #0xf]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc200(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x24) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x48) = r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x19) = (uint8_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x20) = (uint8_t)r3;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe);
    r2 = r2 & 2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xe) = (uint8_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xf) = (uint8_t)r3;
    return a0;
}
