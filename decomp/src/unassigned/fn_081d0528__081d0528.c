/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d0528 — S705 CM4 image, flash 0x081D0528, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d0528__081d0528.c.
 *
 * Original disassembly:
 *   cbnz r0, .L81d0532_081d0528
 *   ldr r3, [pc, #0xc]
 *   str r1, [r3]
 *   .L81d052e_081d0528:
 *   mov r0, r1
 *   bx lr
 *   .L81d0532_081d0528:
 *   mov.w r1, #-1
 *   b .L81d052e_081d0528
 *   .word 0x0428fcdc  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d0528(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        return 0xffffffffu;
    }
    *(uint32_t *)(uintptr_t)0x0428fcdc = a1;
    return a1;
}
