/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835d9e0 — S605 CM4 image, flash 0x0835D9E0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835d9e0__0835d9e0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   bl ext_0835e190
 *   cbz r0, .L835d9fa_0835d9e0
 *   ldrh r2, [r0]
 *   movs r4, #1
 *   strb r4, [r0, r2]
 *   movs r1, #7
 *   bl ext_0835ac14
 *   mov r0, r4
 *   .L835d9fa_0835d9e0:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ac14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e190(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835d9e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r2 = 1;
    r1 = 0;
    r0 = ext_0835e190(r0, r1, r2, r3);
    if (r0 == 0)
        return r0;
    r2 = *(uint16_t *)((uint8_t *)(uintptr_t)r0);
    r4 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r2) = (uint8_t)r4;
    r1 = 7;
    r0 = ext_0835ac14(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
