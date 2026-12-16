/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d9af4 — S705 CM4 image, flash 0x081D9AF4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d9af4__081d9af4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #8]
 *   bl ext_081d923c
 *   ldr r0, [pc, #0]
 *   pop {r3, pc}
 *   .word 0x0424a2b8  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d923c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9af4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = 0x0424a2b8;
    r0 = ext_081d923c(r0, r1, r2, r3);
    r0 = 0x0424a2b8;
    return r0;
}
