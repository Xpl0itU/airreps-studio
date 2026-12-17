/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08222640 — S605 CM4 image, flash 0x08222640, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08222640__08222640.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #8]
 *   bl ext_0821f0dc
 *   ldr r0, [pc, #0]
 *   pop {r3, pc}
 *   .word 0x14234b62  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f0dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08222640(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x14234b62u;
    (void)ext_0821f0dc(r0, a1, a2, a3);
    r0 = 0x14234b62u;
    return r0;
}
