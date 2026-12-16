/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 55 seeded input cases (73 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 55 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081eae8c — S705 CM4 image, flash 0x081EAE8C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081eae8c__081eae8c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3]
 *   cbz r2, .L81eae98_081eae8c
 *   ldr r3, [r3, #4]
 *   cbz r3, .L81eae98_081eae8c
 *   bx r3
 *   .L81eae98_081eae8c:
 *   bx lr
 *   .word 0x1423115c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081eae8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t *r3 = (uint8_t *)(uintptr_t)0x1423115c;
    uint32_t r2 = *(uint8_t *)r3;
    if (r2 != 0) {
        uint32_t target = *(uint32_t *)(r3 + 4);
        if (target != 0) {
            return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)target)(a0, a1, r2, target);
        }
    }
    return a0;
}
