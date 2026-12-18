/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835cf5c — S605 CM4 image, flash 0x0835CF5C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835cf5c__0835cf5c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r0, r4, [r0]
 *   mov r3, r1
 *   umull.w r0, r1, r0, r1
 *   mla.w r1, r3, r4, r1
 *   strd.w r0, r1, [r2]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835cf5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r3 = a1;
    uint64_t p = (uint64_t)r0 * (uint64_t)a1;
    r0 = (uint32_t)p;
    uint32_t r1 = (uint32_t)(p >> 32);
    r1 = r3 * r4 + r1;
    *(uint32_t *)(uintptr_t)a2 = r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = r1;
    return r0;
}
