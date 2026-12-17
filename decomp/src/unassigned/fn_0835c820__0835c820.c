/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835c820 — S605 CM4 image, flash 0x0835C820, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835c820__0835c820.c.
 *
 * Original disassembly:
 *   movs r3, #8
 *   strb r3, [r0]
 *   movs r3, #0x28
 *   strb r3, [r0, #1]
 *   movs r2, #7
 *   adds r1, #1
 *   adds r0, #2
 *   b.w ext_0833e924
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833e924(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835c820(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 8;
    *(uint8_t *)(uintptr_t)a0 = (uint8_t)r3;
    r3 = 0x28;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = (uint8_t)r3;
    uint32_t r2 = 7;
    a1 = a1 + 1;
    a0 = a0 + 2;
    return ext_0833e924(a0, a1, r2, a3);
}
