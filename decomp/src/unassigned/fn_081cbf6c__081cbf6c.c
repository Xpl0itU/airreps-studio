/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cbf6c — S705 CM4 image, flash 0x081CBF6C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cbf6c__081cbf6c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #1
 *   movs r0, #0
 *   bl ext_081cbf28
 *   movs r1, #1
 *   mov r0, r1
 *   bl ext_081cbf28
 *   pop.w {r3, lr}
 *   movs r1, #1
 *   movs r0, #2
 *   b.w ext_081cbf28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cbf28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cbf6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r1 = 1;
    r0 = 0;
    (void)ext_081cbf28(r0, r1, r2, r3);
    r1 = 1;
    r0 = r1;
    (void)ext_081cbf28(r0, r1, r2, r3);
    r1 = 1;
    r0 = 2;
    return ext_081cbf28(r0, r1, r2, r3);
}
