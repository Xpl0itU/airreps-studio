/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08336794 — S705 CM4 image, flash 0x08336794, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08336794__08336794.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   movs r0, #0x20
 *   bl ext_083379e8
 *   mov r4, r0
 *   cbz r0, .L83367ac_08336794
 *   movs r5, #0
 *   str.w r5, [r0], #4
 *   bl ext_08335764
 *   strb r5, [r4, #0x1c]
 *   .L83367ac_08336794:
 *   mov r0, r4
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08335764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083379e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08336794(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    uint32_t r0 = 0x20;
    r0 = ext_083379e8(r0, a1, a2, a3);
    uint32_t r4 = r0;
    if (r0 != 0) {
        uint32_t r5 = 0;
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 = r0 + 4;
        (void)ext_08335764(r0, a1, a2, a3);
        *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = (uint8_t)r5;
    }
    return r4;
}
