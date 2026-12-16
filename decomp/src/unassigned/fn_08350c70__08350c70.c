/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08350c70 — S705 CM4 image, flash 0x08350C70, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08350c70__08350c70.c.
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

uint32_t fn_08350c70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a2 = 0xb100020c;
    a3 = *(uint32_t *)(uintptr_t)a2;
    a0 = a0 & 0x7f;
    a3 = a3 & ~(uint32_t)0x7f;
    a3 = a3 | a0;
    *(uint32_t *)(uintptr_t)a2 = a3;
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x38);
    a3 = a3 & ~(uint32_t)0x7f;
    a0 = a0 | a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x38) = a0;
    return a0;
}
