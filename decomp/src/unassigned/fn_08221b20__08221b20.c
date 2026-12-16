/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08221b20 — S705 CM4 image, flash 0x08221B20, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08221b20__08221b20.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #8]
 *   bl ext_0821e5bc
 *   ldr r0, [pc, #0]
 *   pop {r3, pc}
 *   .word 0x14234bde  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e5bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08221b20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0821e5bc(0x14234bde, a1, a2, a3);
    return 0x14234bde;
}
