/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828b3cc — S705 CM4 image, flash 0x0828B3CC, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828b3cc__0828b3cc.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x10]
 *   mov r4, r1
 *   movs r2, #0x10
 *   movs r1, #0
 *   mov r0, r5
 *   bl ext_08262838
 *   str r4, [r5, #4]
 *   pop {r3, r4, r5, pc}
 *   .word 0x14241420  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828b3cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r4;
    uint32_t r5 = 0x14241420;
    (void)a0;
    r4 = a1;
    r2 = 0x10;
    r1 = 0;
    r0 = r5;
    r0 = ext_08262838(r0, r1, r2, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r4;
    return r0;
}
