/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082c252a — S605 CM4 image, flash 0x082C252A, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082c252a__082c252a.c.
 *
 * Original disassembly:
 *   ldrh r2, [r1]
 *   mov r3, r1
 *   orr.w r0, r0, #0x20
 *   add r1, r2
 *   strb r0, [r3, r2]
 *   movs r2, #0x10
 *   strb r2, [r1, #1]
 *   mov r0, r3
 *   movs r1, #1
 *   b.w ext_082cf578
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c252a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3;
    r2 = *(uint16_t *)(uintptr_t)r1;
    r3 = r1;
    r0 = r0 | 0x20;
    r1 = r1 + r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r2) = (uint8_t)r0;
    r2 = 0x10;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 1) = (uint8_t)r2;
    r0 = r3;
    r1 = 1;
    return ext_082cf578(r0, r1, r2, r3);
}
