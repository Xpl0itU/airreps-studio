/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cc23c — S705 CM4 image, flash 0x081CC23C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cc23c__081cc23c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r2, [pc, #0x10]
 *   cmp r1, #0
 *   ite ne
 *   movne r1, r3
 *   moveq r1, r2
 *   str r1, [r0, #0x14]
 *   bx lr
 *   .word 0x00010801  @ pool +0x10
 *   .word 0x01000801  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc23c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    (void)a3;
    uint32_t r3 = 0x00010801u;
    uint32_t r2 = 0x01000801u;
    uint32_t r1;
    if (a1 != 0u) {
        r1 = r3;
    } else {
        r1 = r2;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14) = r1;
    return a0;
}
