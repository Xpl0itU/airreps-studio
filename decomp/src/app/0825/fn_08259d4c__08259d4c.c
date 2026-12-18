/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08259d4c — S705 CM4 image, flash 0x08259D4C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08259d4c__08259d4c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0823d930
 *   ldr r3, [pc, #0xc]
 *   cmp r0, #0
 *   ite ne
 *   movne r2, #3
 *   moveq r2, #4
 *   strb r2, [r3]
 *   pop {r3, pc}
 *   .word 0x1423ae2f  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823d930(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08259d4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0823d930(a0, a1, a2, a3);
    uint32_t r2 = (r0 != 0) ? 3 : 4;
    *(uint8_t *)(uintptr_t)0x1423ae2f = (uint8_t)r2;
    return r0;
}
