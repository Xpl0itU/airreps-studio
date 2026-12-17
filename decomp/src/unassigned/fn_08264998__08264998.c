/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08264998 — S605 CM4 image, flash 0x08264998, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08264998__08264998.c.
 *
 * Original disassembly:
 *   and.w r3, r1, #0xff
 *   mov r1, r2
 *   push.w {r0, lr}
 *   orr.w r2, r3, r3, lsl #8
 *   orr.w r2, r2, r2, lsl #16
 *   bl ext_082649c6
 *   pop.w {r0, lr}
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082649c6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08264998(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 & 0xff;
    uint32_t r1 = a2;
    uint32_t r2 = r3 | (r3 << 8);
    r2 = r2 | (r2 << 16);
    (void)ext_082649c6(a0, r1, r2, r3);
    return a0;
}
