/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082f8cc8 — S705 CM4 image, flash 0x082F8CC8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082f8cc8__082f8cc8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082f5468
 *   ldr r3, [pc, #8]
 *   strh r4, [r3, #4]
 *   pop.w {r4, lr}
 *   b.w ext_082f5490
 *   .word 0x14246bc0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f5468(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f5490(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f8cc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_082f5468(a0, a1, a2, a3);
    uint32_t r3 = 0x14246bc0;
    *(uint16_t *)((uint8_t *)(uintptr_t)0x14246bc0 + 4) = (uint16_t)r4;
    return ext_082f5490(r0, a1, a2, r3);
}
