/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e9348 — S605 CM4 image, flash 0x081E9348, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e9348__081e9348.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [sp, #0x10]
 *   mov r4, r3
 *   bl ext_081e63b0
 *   mov r2, r5
 *   mov r1, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_081e5ff4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5ff4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e63b0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e9348(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    uint32_t r5;
    uint32_t sp_10;
    r5 = sp_10;
    r4 = r3;
    r0 = ext_081e63b0(r0, r1, r2, r3);
    r2 = r5;
    r1 = r4;
    r3 = a3;
    return ext_081e5ff4(r0, r1, r2, r3);
}
