/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082fc078 — S605 CM4 image, flash 0x082FC078, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082fc078__082fc078.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082f7a34
 *   ldr r3, [pc, #0xc]
 *   strb r4, [r3, #3]
 *   ldr r3, [pc, #0xc]
 *   strb r4, [r3]
 *   pop.w {r4, lr}
 *   b.w ext_082f7a5c
 *   .word 0x14246bb4  @ pool +0x18
 *   .word 0x14208aba  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f7a34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f7a5c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082fc078(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = a0;
    r0 = ext_082f7a34(r0, r1, r2, r3);
    r3 = 0x14246bb4u;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 3) = (uint8_t)r4;
    r3 = 0x14208abau;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r4;
    return ext_082f7a5c(r0, r1, r2, r3);
}
