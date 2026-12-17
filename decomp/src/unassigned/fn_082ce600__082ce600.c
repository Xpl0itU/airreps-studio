/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ce600 — S605 CM4 image, flash 0x082CE600, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ce600__082ce600.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   lsrs r2, r0, #3
 *   ldr r1, [r3]
 *   and.w r0, r0, #7
 *   movs r3, #1
 *   lsls r3, r0
 *   ldrb r0, [r1, r2]
 *   bic.w r0, r0, r3
 *   strb r0, [r1, r2]
 *   bx lr
 *   .word 0x14244634  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ce600(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14244634;
    uint32_t r2 = a0 >> 3;
    uint32_t r1 = *(uint32_t *)(uintptr_t)r3;
    a0 &= 7;
    r3 = 1;
    r3 <<= a0;
    a0 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r2);
    a0 &= ~r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r2) = (uint8_t)a0;
    return a0;
}
