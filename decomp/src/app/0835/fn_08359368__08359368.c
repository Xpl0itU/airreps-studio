/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08359368 — S705 CM4 image, flash 0x08359368, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08359368__08359368.c.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   ldrd.w r2, r3, [r1]
 *   ldrd.w r4, r5, [r0]
 *   cmp r5, r3
 *   itte eq
 *   cmpeq r4, r2
 *   moveq r0, #1
 *   movne r0, #0
 *   pop {r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08359368(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)(uintptr_t)a1;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t r4 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = (r4 == r2 && r5 == r3) ? 1 : 0;
    return r0;
}
