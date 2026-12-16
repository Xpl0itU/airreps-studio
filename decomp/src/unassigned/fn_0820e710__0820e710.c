/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820e710 — S705 CM4 image, flash 0x0820E710, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820e710__0820e710.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x14]
 *   movs r0, #1
 *   bl ext_081ff254
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   movs r0, #2
 *   b.w ext_081ff254
 *   .word 0x08211fd5  @ pool +0x18
 *   .word 0x08214eb9  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff254(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e710(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2 = a2, r3 = a3;
    r1 = 0x08211fd5;
    r0 = 1;
    (void)ext_081ff254(r0, r1, r2, r3);
    r1 = 0x08214eb9;
    r0 = 2;
    return ext_081ff254(r0, r1, r2, r3);
}
