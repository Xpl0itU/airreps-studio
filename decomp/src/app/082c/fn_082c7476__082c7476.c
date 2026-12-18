/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082c7476 — S705 CM4 image, flash 0x082C7476, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082c7476__082c7476.c.
 *
 * Original disassembly:
 *   ldrh r3, [r2]
 *   push {r4}
 *   adds r4, r2, r3
 *   orr.w r1, r1, #0x6e
 *   strb r1, [r2, r3]
 *   strh.w r0, [r4, #1]
 *   ldr.w r4, [sp], #4
 *   movs r1, #1
 *   mov r0, r2
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c7476(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a2;
    uint32_t r4 = a2 + r3;
    uint32_t r1 = a1 | 0x6e;
    *(uint8_t *)(uintptr_t)(a2 + r3) = (uint8_t)r1;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 1) = (uint16_t)a0;
    r1 = 1;
    return ext_082cd418(a2, r1, a2, r3);
}
