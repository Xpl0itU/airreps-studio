/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083548bc — S605 CM4 image, flash 0x083548BC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083548bc__083548bc.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x18]
 *   ldr r3, [r2]
 *   and.w r0, r0, #0x7f
 *   bic.w r3, r3, #0x7f
 *   orrs r3, r0
 *   str r3, [r2]
 *   ldr r3, [r2, #0x38]
 *   bic.w r3, r3, #0x7f
 *   orrs r0, r3
 *   str r0, [r2, #0x38]
 *   bx lr
 *   .word 0xb100020c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083548bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0xb100020cu;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r2;
    uint32_t r0 = a0 & 0x7fu;

    r3 &= ~0x7fu;
    r3 |= r0;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x38);
    r3 &= ~0x7fu;
    r0 |= r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x38) = r0;
    return r0;
}
