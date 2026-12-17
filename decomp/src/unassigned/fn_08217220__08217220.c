/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08217220 — S605 CM4 image, flash 0x08217220, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08217220__08217220.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   bl ext_08222ba0
 *   ldrh r3, [r4, #0x10]
 *   str r3, [sp]
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   mov r3, r4
 *   movs r2, #2
 *   bl ext_08305298
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x06079f96  @ pool +0x1c
 *   .word 0x083353c8  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08222ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08217220(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_08222ba0(a0, a1, a2, a3);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x10);
    uint32_t sp0 = r3;
    (void)sp0;
    uint32_t r1 = 0x06079f96u;
    r0 = 0x083353c8u;
    r3 = r4;
    uint32_t r2 = 2;
    r0 = ext_08305298(r0, r1, r2, r3);
    return r0;
}
