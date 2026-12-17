/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 66 seeded input cases (62 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 66 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081db81c — S605 CM4 image, flash 0x081DB81C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081db81c__081db81c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3]
 *   cbz r2, .L81db828_081db81c
 *   ldrd.w r2, r0, [r3, #0x38]
 *   bx r2
 *   .L81db828_081db81c:
 *   bx lr
 *   .word 0x1420a508  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db81c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t r2b = *(uint8_t *)(uintptr_t)0x1420a508;
    if (r2b == 0) {
        return a0;
    }
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)0x1420a508 + 0x38);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)0x1420a508 + 0x3c);
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r2)(r0, a1, a2, a3);
}
