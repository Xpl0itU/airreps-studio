/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08259d64 — S705 CM4 image, flash 0x08259D64, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08259d64__08259d64.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   movs r2, #1
 *   strb r2, [r3]
 *   bl ext_08259a6c
 *   pop.w {r3, lr}
 *   movw.w r0, #0x5dc
 *   b.w ext_08259a94
 *   .word 0x1423ae2d  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08259a6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259a94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08259d64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)0x1423ae2d = 1;
    (void)ext_08259a6c(a0, a1, 1, 0x1423ae2d);
    return ext_08259a94(0x5dc, a1, 1, a3);
}
