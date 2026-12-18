/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd9b0 — S705 CM4 image, flash 0x081FD9B0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd9b0__081fd9b0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   str r3, [r0]
 *   ldr r3, [pc, #8]
 *   ldrb r0, [r3]
 *   bx lr
 *   .word 0x14232144  @ pool +0xc
 *   .word 0x1423216c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fd9b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14232144u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0) = r3;
    r3 = 0x1423216cu;
    return *(uint8_t *)((uint8_t *)(uintptr_t)r3);
}
