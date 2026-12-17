/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08222530 — S605 CM4 image, flash 0x08222530, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08222530__08222530.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0xc]
 *   movs r0, #2
 *   mov r1, r4
 *   bl ext_0821f138
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14234b5c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f138(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08222530(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14234b5cu;
    (void)ext_0821f138(2, r4, a2, a3);
    return r4;
}
