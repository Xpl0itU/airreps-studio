/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08239140 — S605 CM4 image, flash 0x08239140, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08239140__08239140.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082390cc
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   bl ext_08305298
 *   ldr r3, [pc, #0xc]
 *   str r4, [r3, #8]
 *   pop {r4, pc}
 *   .word 0x0609c01a  @ pool +0x18
 *   .word 0x0833525c  @ pool +0x1c
 *   .word 0x1420a1c4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082390cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08239140(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_082390cc(a0, a1, a2, a3);
    uint32_t r1 = 0x0609c01a;
    r0 = 0x0833525c;
    uint32_t r2 = 0;
    r0 = ext_08305298(r0, r1, r2, a3);
    uint32_t r3 = 0x1420a1c4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8) = r4;
    return r0;
}
