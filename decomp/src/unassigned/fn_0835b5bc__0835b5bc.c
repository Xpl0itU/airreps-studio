/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835b5bc — S605 CM4 image, flash 0x0835B5BC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835b5bc__0835b5bc.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   ldr r2, [pc, #0x14]
 *   add r3, r0
 *   mov.w r1, #0x1b4
 *   ldrb.w r3, [r3, #-0x2]
 *   mla.w r3, r1, r3, r2
 *   str.w r0, [r3, #0x5f0]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835b5bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    uint32_t r2 = 0x04025b98;
    r3 = r3 + a0;
    uint32_t r1 = 0x1b4;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 0x2);
    r3 = r1 * r3 + r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x5f0) = a0;
    return a0;
}
