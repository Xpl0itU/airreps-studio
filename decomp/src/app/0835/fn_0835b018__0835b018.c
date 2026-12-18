/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835b018 — S705 CM4 image, flash 0x0835B018, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835b018__0835b018.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0835ae4c
 *   pop.w {r3, lr}
 *   b.w ext_0835afa4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ae4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835afa4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835b018(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = ext_0835ae4c(r0, r1, r2, r3);
    return ext_0835afa4(r0, r1, r2, r3);
}
