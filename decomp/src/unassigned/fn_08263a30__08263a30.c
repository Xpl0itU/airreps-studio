/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08263a30 — S605 CM4 image, flash 0x08263A30, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08263a30__08263a30.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   bl ext_081fe37c
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_081fe37c
 *   .word 0x0832578c  @ pool +0x14
 *   .word 0x08325870  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe37c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08263a30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    r0 = 0x0832578cu;
    r0 = ext_081fe37c(r0, a1, a2, a3);
    r0 = 0x08325870u;
    return ext_081fe37c(r0, a1, a2, a3);
}
