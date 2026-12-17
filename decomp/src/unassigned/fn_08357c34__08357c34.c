/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08357c34 — S605 CM4 image, flash 0x08357C34, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08357c34__08357c34.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08357c00
 *   pop.w {r3, lr}
 *   movs r1, #0x14
 *   movs r0, #0x6d
 *   b.w ext_08356b68
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356b68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08357c00(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08357c34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08357c00(a0, a1, a2, a3);
    return ext_08356b68(0x6d, 0x14, a2, a3);
}
