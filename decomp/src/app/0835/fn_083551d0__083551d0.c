/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083551d0 — S605 CM4 image, flash 0x083551D0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083551d0__083551d0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_083551a6
 *   ldr.w r3, [r4, #0x130]
 *   ldrh r2, [r3]
 *   movs r3, #1
 *   lsl.w r0, r3, r0
 *   tst r2, r0
 *   ite ne
 *   movne r0, r3
 *   moveq r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083551a6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083551d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_083551a6(a0, a1, a2, a3);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x130);
    uint32_t r2 = *(uint16_t *)(uintptr_t)r3;

    r3 = 1;
    r0 = r3 << r0;
    if ((r2 & r0) != 0) {
        r0 = r3;
    } else {
        r0 = 0;
    }
    return r0;
}
