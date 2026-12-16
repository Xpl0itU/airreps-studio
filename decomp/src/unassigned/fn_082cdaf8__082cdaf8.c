/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cdaf8 — S705 CM4 image, flash 0x082CDAF8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cdaf8__082cdaf8.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r0
 *   bl ext_08301fc8
 *   ldr r3, [r4, #4]
 *   movs r5, #0
 *   str r5, [r3]
 *   bl ext_08301748
 *   ldr r1, [r4]
 *   mov r0, r5
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_08300fb8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08300fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301748(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301fc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cdaf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3, r4, r5;
    r4 = a0;
    r1 = a1;
    r2 = a2;
    r0 = ext_08301fc8(a0, r1, r2, a3);
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r5 = 0;
    *(uint32_t *)(uintptr_t)r3 = r5;
    r0 = ext_08301748(r0, r1, r2, r3);
    r1 = *(uint32_t *)(uintptr_t)r4;
    r0 = r5;
    return ext_08300fb8(r0, r1, r2, a3);
}
