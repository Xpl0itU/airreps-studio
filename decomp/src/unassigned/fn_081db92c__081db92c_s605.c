/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081db92c — S605 CM4 image, flash 0x081DB92C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081db92c__081db92c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   lsls r0, r0, #3
 *   ldr r3, [r4, #0x30]
 *   movs r2, #0x7f
 *   lsls r2, r0
 *   bic.w r3, r3, r2
 *   lsl.w r0, r1, r0
 *   orrs r3, r0
 *   str r3, [r4, #0x30]
 *   pop {r4, pc}
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db92c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    uint32_t r4 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = a0 << 3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x30);
    uint32_t r2 = 0x7fU << r0;
    r3 &= ~r2;
    r0 = a1 << r0;
    r3 |= r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x30) = r3;
    return r0;
}
