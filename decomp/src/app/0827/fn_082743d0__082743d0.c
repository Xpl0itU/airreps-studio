/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082743d0 — S605 CM4 image, flash 0x082743D0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082743d0__082743d0.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   movs r2, #0
 *   mov r4, r0
 *   mov r5, r1
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   bl ext_081fcde4
 *   mov r1, r5
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_082742f4
 *   .word 0x0830b793  @ pool +0x1c
 *   .word 0x0604cad4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcde4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082742f4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082743d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = 0x0830b793u;
    uint32_t r1 = 0x0604cad4u;
    (void)ext_081fcde4(r0, r1, r2, a3);
    r1 = r5;
    r0 = r4;
    return ext_082742f4(r0, r1, r2, a3);
}
