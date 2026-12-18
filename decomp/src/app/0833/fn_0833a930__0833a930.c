/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833a930 — S605 CM4 image, flash 0x0833A930, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833a930__0833a930.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   movs r0, #0x20
 *   bl ext_0833c074
 *   mov r4, r0
 *   cbz r0, .L833a948_0833a930
 *   movs r5, #0
 *   str.w r5, [r0], #4
 *   bl ext_08339900
 *   strb r5, [r4, #0x1c]
 *   .L833a948_0833a930:
 *   mov r0, r4
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08339900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833c074(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833a930(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0833c074(0x20, a1, a2, a3);
    uint32_t r4 = r0;
    if (r0 == 0) {
        goto L833a948_0833a930;
    }
    uint32_t r5 = 0;
    *(uint32_t *)(uintptr_t)r0 = r5;
    r0 = r0 + 4;
    (void)ext_08339900(r0, a1, a2, a3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = (uint8_t)r5;
L833a948_0833a930:
    return r4;
}
