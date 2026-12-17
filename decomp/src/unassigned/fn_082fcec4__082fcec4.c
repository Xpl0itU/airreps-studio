/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082fcec4 — S605 CM4 image, flash 0x082FCEC4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082fcec4__082fcec4.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   bl ext_082f7a34
 *   ldr r3, [pc, #0x10]
 *   ldrh r0, [r3, #4]
 *   str r0, [sp, #4]
 *   bl ext_082f7a5c
 *   ldr r0, [sp, #4]
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   b.w ext_082fc098
 *   .word 0x14246bb4  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f7a34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f7a5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fc098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082fcec4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stk[3];
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    stk[0] = a0;
    stk[1] = a1;
    stk[2] = a2;
    r0 = ext_082f7a34(r0, r1, r2, r3);
    r3 = 0x14246bb4u;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 4);
    stk[1] = r0;
    r0 = ext_082f7a5c(r0, r1, r2, r3);
    r0 = stk[1];
    return r0;
    return ext_082fc098(r0, r1, r2, r3);
}
