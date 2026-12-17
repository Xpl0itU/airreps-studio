/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0829a2d0 — S605 CM4 image, flash 0x0829A2D0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0829a2d0__0829a2d0.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r1
 *   mov r1, r2
 *   mov r2, r4
 *   mov r5, r3
 *   bl ext_082999a6
 *   ldrh r3, [r4]
 *   mov r0, r4
 *   strb r5, [r4, r3]
 *   movs r1, #0
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_082cf578
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082999a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829a2d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r1 = a2;
    uint32_t r2 = r4;
    uint32_t r5 = a3;
    (void)ext_082999a6(a0, r1, r2, a3);
    uint32_t r3 = *(uint16_t *)(uintptr_t)r4;
    uint32_t r0 = r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + r3) = (uint8_t)r5;
    r1 = 0;
    r3 = a3;
    return ext_082cf578(r0, r1, r2, r3);
}
