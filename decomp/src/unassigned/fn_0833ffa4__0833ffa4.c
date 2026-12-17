/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833ffa4 — S605 CM4 image, flash 0x0833FFA4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833ffa4__0833ffa4.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   itte ls
 *   ldrls r3, [pc, #8]
 *   ldrsbls.w r0, [r3, r0, lsl #2]
 *   movhi.w r0, #-1
 *   bx lr
 *   .word 0x0428fcdc  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ffa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 1u) {
        uint32_t r3 = 0x0428fcdc;
        return (uint32_t)(int32_t)*(int8_t *)((uint8_t *)(uintptr_t)r3 + ((uintptr_t)a0 << 2));
    }
    return 0xffffffff;
}
