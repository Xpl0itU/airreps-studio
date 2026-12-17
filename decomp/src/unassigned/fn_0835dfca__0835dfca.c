/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835dfca — S605 CM4 image, flash 0x0835DFCA, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835dfca__0835dfca.c.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   ldrh r2, [r0]
 *   adds r4, r0, r2
 *   movs r5, #0xf
 *   strb r5, [r0, r2]
 *   strh r1, [r4, #2]
 *   pop {r4, r5}
 *   movs r1, #7
 *   b.w ext_0835ac14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ac14(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835dfca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r4, r5;
    r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a0);
    r4 = a0 + r2;
    r5 = 0xf;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = (uint8_t)r5;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 2) = (uint16_t)a1;
    return ext_0835ac14(a0, 7, r2, a3);
}
