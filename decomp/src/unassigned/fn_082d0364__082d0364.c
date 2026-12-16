/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d0364 — S705 CM4 image, flash 0x082D0364, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d0364__082d0364.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082d02d4
 *   movs r2, #0xc
 *   movs r1, #0
 *   bl ext_08262838
 *   pop.w {r3, lr}
 *   b.w ext_082d0088
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0088(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d02d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d0364(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082d02d4(a0, a1, a2, a3);
    r0 = ext_08262838(r0, 0, 0xc, a3);
    return ext_082d0088(r0, 0, 0xc, a3);
}
