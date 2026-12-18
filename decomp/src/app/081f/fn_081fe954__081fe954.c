/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fe954 — S605 CM4 image, flash 0x081FE954, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fe954__081fe954.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r1, [pc, #0x14]
 *   mov r4, r0
 *   movs r2, #0
 *   ldr r0, [pc, #0x10]
 *   bl ext_08305298
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081fe820
 *   .word 0x0605e762  @ pool +0x18
 *   .word 0x08334b78  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe820(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fe954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r1 = 0x0605e762;
    uint32_t r2 = 0;
    uint32_t r0 = 0x08334b78;
    r0 = ext_08305298(r0, r1, r2, a3);
    r0 = r4;
    return ext_081fe820(r0, r1, r2, a3);
}
