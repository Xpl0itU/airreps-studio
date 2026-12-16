/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08262838 — S705 CM4 image, flash 0x08262838, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08262838__08262838.c.
 *
 * Original disassembly:
 *   and.w r3, r1, #0xff
 *   mov r1, r2
 *   push.w {r0, lr}
 *   orr.w r2, r3, r3, lsl #8
 *   orr.w r2, r2, r2, lsl #16
 *   bl ext_08262866
 *   pop.w {r0, lr}
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262866(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08262838(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r3 = r1 & 0xff;
    r1 = r2;
    r2 = r3 | (r3 << 8);
    r2 = r2 | (r2 << 16);
    (void)ext_08262866(r0, r1, r2, r3);
    return r0;
}
