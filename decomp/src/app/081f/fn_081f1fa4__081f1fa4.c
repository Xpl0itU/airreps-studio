/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f1fa4 — S605 CM4 image, flash 0x081F1FA4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f1fa4__081f1fa4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   ldrsh.w r3, [r3]
 *   cmp r3, #0
 *   bge .L81f1fc0_081f1fa4
 *   ldr r3, [pc, #0x18]
 *   ldrsh.w r3, [r3]
 *   cmp r3, #0
 *   blt .L81f1fc0_081f1fa4
 *   movs r1, #1
 *   movs r0, #6
 *   b.w ext_081f1e7c
 *   .L81f1fc0_081f1fa4:
 *   bx lr
 *   .word 0x14230cb8  @ pool +0x20
 *   .word 0x14230cba  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f1e7c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f1fa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r3 = *(int16_t *)(uintptr_t)0x14230cb8;
    if (r3 < 0) {
        r3 = *(int16_t *)(uintptr_t)0x14230cba;
        if (r3 >= 0) {
            return ext_081f1e7c(6, 1, a2, a3);
        }
    }
    return a0;
}
