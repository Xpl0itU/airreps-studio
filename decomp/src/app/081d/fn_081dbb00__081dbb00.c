/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dbb00 — S605 CM4 image, flash 0x081DBB00, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dbb00__081dbb00.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   cbnz r0, .L81dbb10_081dbb00
 *   ldr r2, [r3, #0x4c]
 *   orr.w r1, r2, r1, lsl #20
 *   str r1, [r3, #0x4c]
 *   bx lr
 *   .L81dbb10_081dbb00:
 *   ldr r1, [r3, #0x4c]
 *   orr.w r1, r1, #0x10000
 *   str r1, [r3, #0x4c]
 *   str r2, [r3, #0x50]
 *   bx lr
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbb00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = a2;
    if (a0 != 0) {
        uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c);
        r1 |= 0x10000U;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r1;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = r2;
        return a0;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c);
    uint32_t r1 = r2 | (a1 << 20);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x4c) = r1;
    return a0;
}
