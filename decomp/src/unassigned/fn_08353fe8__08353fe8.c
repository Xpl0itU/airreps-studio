/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08353fe8 — S705 CM4 image, flash 0x08353FE8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08353fe8__08353fe8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08353fb4
 *   pop.w {r3, lr}
 *   movs r1, #0x14
 *   movs r0, #0x6d
 *   b.w ext_08352f1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08352f1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08353fb4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08353fe8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08353fb4(a0, a1, a2, a3);
    a1 = 0x14;
    a0 = 0x6d;
    return ext_08352f1c(a0, a1, a2, a3);
}
